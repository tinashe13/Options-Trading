#pragma once

#include <thread>
#include <atomic>
#include <string>
#include <vector>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <mutex>
#include <map>
#include <algorithm>
#include <chrono>
#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#if defined(_MSC_VER)
#pragma comment(lib, "Ws2_32.lib")
#endif
#else
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#endif

#include "util/state.hpp"
#ifdef _WIN32
#include "util/http_client_win.hpp"
#endif

namespace httpmini {

class Server {
 public:
  explicit Server(int port) : port_(port) {}
  ~Server() { stop(); }

  void start() {
    running_.store(true);
    th_ = std::thread([this]{ run(); });
    refresher_running_.store(true);
    refresh_th_ = std::thread([this]{ refresher_loop(); });
  }
  void stop() {
    if (running_.exchange(false)) {
      #ifdef _WIN32
      closesocket(listen_fd_);
      WSACleanup();
      #else
      close(listen_fd_);
      #endif
      if (th_.joinable()) th_.join();
    }
    if (refresher_running_.exchange(false)) {
      if (refresh_th_.joinable()) refresh_th_.join();
    }
  }

 private:
  void run() {
    #ifdef _WIN32
    WSADATA wsaData; 
    if (WSAStartup(MAKEWORD(2,2), &wsaData) != 0) {
      printf("WSAStartup failed\n");
      return;
    }
    #endif
    listen_fd_ = (int)socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd_ < 0) {
      printf("Socket creation failed\n");
      return;
    }
    
    int opt=1; setsockopt(listen_fd_, SOL_SOCKET, SO_REUSEADDR, (char*)&opt, sizeof(opt));
    sockaddr_in addr{}; 
    addr.sin_family = AF_INET; 
    addr.sin_addr.s_addr = htonl(INADDR_ANY); 
    addr.sin_port = htons((uint16_t)port_);
    
    if (bind(listen_fd_, (sockaddr*)&addr, sizeof(addr)) < 0) {
      printf("Bind failed on port %d\n", port_);
      #ifdef _WIN32
      closesocket(listen_fd_);
      #else
      close(listen_fd_);
      #endif
      return;
    }
    
    if (listen(listen_fd_, 16) < 0) {
      printf("Listen failed on port %d\n", port_);
      #ifdef _WIN32
      closesocket(listen_fd_);
      #else
      close(listen_fd_);
      #endif
      return;
    }
    
    printf("HTTP server listening on port %d\n", port_);
    while (running_.load()) {
      sockaddr_in caddr{}; socklen_t clen=sizeof(caddr);
      int cfd = (int)accept(listen_fd_, (sockaddr*)&caddr, &clen);
      if (cfd<0) continue;
      handle_client(cfd);
      #ifdef _WIN32
      closesocket(cfd);
      #else
      close(cfd);
      #endif
    }
  }

  void write_all(int fd, const char* s) {
    #ifdef _WIN32
    send(fd, s, (int)std::strlen(s), 0);
    #else
    ::send(fd, s, std::strlen(s), 0);
    #endif
  }

  void handle_client(int fd) {
    char req[1024];
    #ifdef _WIN32
    int n = recv(fd, req, sizeof(req)-1, 0);
    #else
    int n = (int)recv(fd, req, sizeof(req)-1, 0);
    #endif
    if (n<=0) { return; }
    req[n]=0;
    
    // Handle preflight CORS requests for any endpoint
    if (std::strncmp(req, "OPTIONS", 7)==0) {
      const char* cors_response = 
        "HTTP/1.1 200 OK\r\n"
        "Access-Control-Allow-Origin: *\r\n"
        "Access-Control-Allow-Methods: GET, POST, PUT, DELETE, OPTIONS\r\n"
        "Access-Control-Allow-Headers: Content-Type, Authorization, X-Requested-With\r\n"
        "Access-Control-Max-Age: 86400\r\n"
        "Content-Length: 0\r\n\r\n";
      write_all(fd, cors_response);
      return;
    }
    if (std::strncmp(req, "GET /api/state", 14)==0) {
      char body[256]; util::build_snapshot_json(body, sizeof(body));
      char hdr[512];
      std::snprintf(hdr, sizeof(hdr),
        "HTTP/1.1 200 OK\r\nContent-Type: application/json\r\nAccess-Control-Allow-Origin: *\r\nContent-Length: %zu\r\n\r\n",
        std::strlen(body));
      write_all(fd, hdr); write_all(fd, body);
    } else if (std::strncmp(req, "GET /api/search?", 17)==0) {
      // Expect /api/search?q=TSLA
      const char* q = std::strstr(req, "q=");
      std::string sym;
      if (q) { q+=2; while (*q && *q!=' ' && *q!='&' && *q!='\r' && *q!='\n') { sym.push_back(*q++); } }
      std::string body = "{}";
      #ifdef _WIN32
      if (!sym.empty()) {
        std::wstring host = L"finnhub.io";
        std::wstring path = L"/api/v1/search?q=";
        for (char c: sym) path.push_back((wchar_t)c);
        path += L"&token=";
        const char* key = std::getenv("FINNHUB_API_KEY");
        std::string k = key?key:"";
        if (k.empty()) k = "d2jsfs9r01qj8a5kv8ngd2jsfs9r01qj8a5kv8o0";
        for (char c: k) path.push_back((wchar_t)c);
        std::string out;
        if (util::http_get_https_winhttp(host, path, out)) body = out;
      }
      #endif
      char hdr[256];
      std::snprintf(hdr, sizeof(hdr), "HTTP/1.1 200 OK\r\nContent-Type: application/json\r\nAccess-Control-Allow-Origin: *\r\nContent-Length: %zu\r\n\r\n", body.size());
      write_all(fd, hdr); write_all(fd, body.c_str());
    } else if (std::strncmp(req, "GET /api/quote?", 16)==0) {
      // Expect /api/quote?symbol=AAPL
      const char* s = std::strstr(req, "symbol=");
      std::string sym;
      if (s) { s+=7; while (*s && *s!=' ' && *s!='&' && *s!='\r' && *s!='\n') { sym.push_back(*s++); } }
      std::string body = "{}";
      #ifdef _WIN32
      if (!sym.empty()) {
        std::wstring host = L"finnhub.io";
        std::wstring path = L"/api/v1/quote?symbol=";
        for (char c: sym) path.push_back((wchar_t)c);
        path += L"&token=";
        const char* key = std::getenv("FINNHUB_API_KEY");
        std::string k = key?key:"";
        if (k.empty()) k = "d2jsfs9r01qj8a5kv8ngd2jsfs9r01qj8a5kv8o0";
        for (char c: k) path.push_back((wchar_t)c);
        std::string out;
        if (util::http_get_https_winhttp(host, path, out)) body = out;
      }
      #endif
      char hdr[256];
      std::snprintf(hdr, sizeof(hdr), "HTTP/1.1 200 OK\r\nContent-Type: application/json\r\nAccess-Control-Allow-Origin: *\r\nContent-Length: %zu\r\n\r\n", body.size());
      write_all(fd, hdr); write_all(fd, body.c_str());
    } else if (std::strncmp(req, "GET /api/config/symbols?", 24)==0) {
      const char* p = std::strstr(req, "list=");
      std::vector<std::string> syms;
      if (p) {
        p += 5;
        std::string acc;
        while (*p && *p!=' ' && *p!='\r' && *p!='\n') {
          if (*p==',') { if (!acc.empty()) { syms.push_back(acc); acc.clear(); } }
          else { acc.push_back(*p); }
          ++p;
        }
        if (!acc.empty()) syms.push_back(acc);
      }
      {
        std::lock_guard<std::mutex> lk(mu_);
        if (!syms.empty()) symbols_ = syms;
      }
      const char* ok = "{\"ok\":true}";
      char hdr[256];
      std::snprintf(hdr, sizeof(hdr), "HTTP/1.1 200 OK\r\nContent-Type: application/json\r\nAccess-Control-Allow-Origin: *\r\nContent-Length: %zu\r\n\r\n", std::strlen(ok));
      write_all(fd, hdr); write_all(fd, ok);
    } else if (std::strncmp(req, "GET /api/quotes", 15)==0) {
      std::string body = "[";
      {
        std::lock_guard<std::mutex> lk(mu_);
        bool first=true;
        for (const auto& kv : quotes_) {
          if (!first) { body += ","; }
          first=false;
          char item[256];
          std::snprintf(item, sizeof(item), "{\"symbol\":\"%s\",\"c\":%.4f,\"dp\":%.4f}", kv.first.c_str(), kv.second.last, kv.second.dp);
          body += item;
        }
      }
      body += "]";
      char hdr[256];
      std::snprintf(hdr, sizeof(hdr), "HTTP/1.1 200 OK\r\nContent-Type: application/json\r\nAccess-Control-Allow-Origin: *\r\nContent-Length: %zu\r\n\r\n", body.size());
      write_all(fd, hdr); write_all(fd, body.c_str());
    } else if (std::strncmp(req, "GET /api/bestrecs", 17)==0) {
      struct Rec { std::string sym; double dp; double price; };
      std::vector<Rec> v;
      {
        std::lock_guard<std::mutex> lk(mu_);
        for (const auto& kv : quotes_) v.push_back({kv.first, kv.second.dp, kv.second.last});
      }
      std::sort(v.begin(), v.end(), [](const Rec& a, const Rec& b){ return std::fabs(a.dp) > std::fabs(b.dp); });
      if (v.size()>3) v.resize(3);
      std::string body = "[";
      for (size_t i=0;i<v.size();++i) {
        // Options strategy logic
        const char* strategy = "";
        const char* reasoning = "";
        double ivol = 0.25 + std::fabs(v[i].dp) * 0.02; // Estimated IV spike
        
        if (v[i].dp < -2.0) {
          strategy = "BUY CALLS";
          reasoning = "Oversold bounce opportunity";
        } else if (v[i].dp > 2.0) {
          strategy = "BUY PUTS";
          reasoning = "Momentum continuation";
        } else if (std::fabs(v[i].dp) < 0.5) {
          strategy = "SELL STRADDLE";
          reasoning = "Low volatility environment";
        } else {
          strategy = v[i].dp < 0 ? "BULL PUT SPREAD" : "BEAR CALL SPREAD";
          reasoning = "Mean reversion play";
        }
        
        double conf = std::min(1.0, std::fabs(v[i].dp)/3.0);
        char item[512];
        std::snprintf(item, sizeof(item), 
          "{\"symbol\":\"%s\",\"strategy\":\"%s\",\"reasoning\":\"%s\",\"iv_est\":%.2f,\"confidence\":%.2f,\"price\":%.2f,\"change\":%.2f}", 
          v[i].sym.c_str(), strategy, reasoning, ivol, conf, v[i].price, v[i].dp);
        body += item; if (i+1<v.size()) body += ",";
      }
      body += "]";
      char hdr[256];
      std::snprintf(hdr, sizeof(hdr), "HTTP/1.1 200 OK\r\nContent-Type: application/json\r\nAccess-Control-Allow-Origin: *\r\nContent-Length: %zu\r\n\r\n", body.size());
      write_all(fd, hdr); write_all(fd, body.c_str());
    } else if (std::strncmp(req, "GET /api/trade/details?", 23)==0) {
      const char* s = std::strstr(req, "symbol=");
      std::string sym;
      if (s) { s+=7; while (*s && *s!=' ' && *s!='&' && *s!='\r' && *s!='\n') { sym.push_back(*s++); } }
      std::string body = "{}";
      
      if (!sym.empty()) {
        Quote q{};
        {
          std::lock_guard<std::mutex> lk(mu_);
          auto it = quotes_.find(sym);
          if (it != quotes_.end()) q = it->second;
        }
        
        if (q.last > 0) {
          // Calculate detailed trade parameters
          double price = q.last;
          double change = q.dp;
          double iv = 0.25 + std::fabs(change) * 0.02;
          
          // Options pricing estimates (simplified)
          double strike_otm = change < 0 ? price * 1.02 : price * 0.98; // 2% OTM
          double days_to_exp = 30; // Monthly options
          double time_to_exp = days_to_exp / 365.0;
          
          // Rough option price estimates using simplified Black-Scholes
          double call_premium = price * 0.03 * iv * std::sqrt(time_to_exp);
          double put_premium = price * 0.03 * iv * std::sqrt(time_to_exp);
          
          const char* strategy = "";
          const char* action = "";
          double entry_price = 0;
          double target_profit = 0;
          double stop_loss = 0;
          const char* instructions = "";
          
          if (change < -2.0) {
            strategy = "Long Call";
            action = "BUY TO OPEN";
            entry_price = call_premium;
            target_profit = entry_price * 2.0;
            stop_loss = entry_price * 0.5;
            instructions = "Buy calls on oversold bounce opportunity";
          } else if (change > 2.0) {
            strategy = "Long Put";
            action = "BUY TO OPEN";
            entry_price = put_premium;
            target_profit = entry_price * 2.0;
            stop_loss = entry_price * 0.5;
            instructions = "Buy puts on momentum continuation";
          } else {
            strategy = "Iron Condor";
            action = "SELL TO OPEN";
            entry_price = (call_premium + put_premium) * 0.3;
            target_profit = entry_price * 0.5;
            stop_loss = entry_price * 2.0;
            instructions = "Sell iron condor in low volatility";
          }
          
          char detailed[1024];
          std::snprintf(detailed, sizeof(detailed),
            "{\"symbol\":\"%s\",\"strategy\":\"%s\",\"action\":\"%s\",\"current_price\":%.2f,\"strike\":%.2f,"
            "\"entry_price\":%.2f,\"target_profit\":%.2f,\"stop_loss\":%.2f,\"iv_est\":%.2f,"
            "\"days_to_exp\":%.0f,\"instructions\":\"%s\",\"max_risk\":%.0f,\"max_reward\":%.0f,"
            "\"breakeven\":%.2f,\"prob_profit\":%.1f}",
            sym.c_str(), strategy, action, price, strike_otm, entry_price, target_profit, stop_loss,
            iv, days_to_exp, instructions, entry_price * 100, target_profit * 100,
            change < 0 ? strike_otm + entry_price : strike_otm - entry_price, 
            std::min(80.0, 40.0 + std::fabs(change) * 5));
          body = detailed;
        }
      }
      
      char hdr[256];
      std::snprintf(hdr, sizeof(hdr), "HTTP/1.1 200 OK\r\nContent-Type: application/json\r\nAccess-Control-Allow-Origin: *\r\nContent-Length: %zu\r\n\r\n", body.size());
      write_all(fd, hdr); write_all(fd, body.c_str());
    } else {
      // Serve static files or 404
      const char* not_found = "HTTP/1.1 404 Not Found\r\nContent-Length: 9\r\n\r\nNot Found";
      write_all(fd, not_found);
    }
  }

  int port_;
  std::atomic<bool> running_{false};
  std::thread th_;
  int listen_fd_ = -1;
  std::atomic<bool> refresher_running_{false};
  std::thread refresh_th_;
  std::mutex mu_;
  struct Quote { double last{0.0}; double dp{0.0}; long long ts{0}; };
  std::map<std::string, Quote> quotes_;
  std::vector<std::string> symbols_;

  static double parse_field(const std::string& s, const char* key) {
    std::string k = std::string("\"") + key + "\":";
    auto p = s.find(k);
    if (p==std::string::npos) return 0.0;
    p += k.size();
    return std::atof(s.c_str()+p);
  }

  void refresher_loop() {
    #ifdef _WIN32
    const char* key = std::getenv("FINNHUB_API_KEY");
    std::string k = key?key:"";
    if (k.empty()) k = "d2jsfs9r01qj8a5kv8ngd2jsfs9r01qj8a5kv8o0";
    if (symbols_.empty()) { symbols_ = {"AAPL","MSFT","NVDA","TSLA"}; }
    while (refresher_running_.load()) {
      std::vector<std::string> syms;
      {
        std::lock_guard<std::mutex> lk(mu_);
        syms = symbols_;
      }
      for (const auto& sym : syms) {
        std::wstring host = L"finnhub.io";
        std::wstring path = L"/api/v1/quote?symbol=";
        for (char c: sym) path.push_back((wchar_t)c);
        path += L"&token=";
        for (char c: k) path.push_back((wchar_t)c);
        std::string out;
        if (util::http_get_https_winhttp(host, path, out)) {
          Quote q; q.last = parse_field(out, "c"); q.dp = parse_field(out, "dp");
          std::lock_guard<std::mutex> lk(mu_);
          quotes_[sym] = q;
        }
      }
      std::this_thread::sleep_for(std::chrono::seconds(5));
    }
    #else
    while (refresher_running_.load()) { std::this_thread::sleep_for(std::chrono::seconds(5)); }
    #endif
  }
};

} // namespace httpmini


