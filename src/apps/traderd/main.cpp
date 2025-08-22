#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <fstream>
#include <sstream>
#include <thread>
#include <chrono>
#include "util/logging.hpp"
#include "bus/Bus.hpp"
#include "md/Messages.hpp"
#include "md/BookBuilder.hpp"
#include "pricing/black_scholes/BlackScholes.hpp"
#include "strategy/IAlpha.hpp"
#include "util/state.hpp"
#include "http_server.hpp"

int main(int argc, char** argv) {
  util::log_info("[SIM] traderd starting (paper mode)");
  
  // Parse command line arguments
  const char* file = "data/sample_ticks.csv";
  int port = 8080;
  bool hold = false;
  
  for (int i = 1; i < argc; i++) {
    if (std::strcmp(argv[i], "--hold") == 0) {
      hold = true;
    } else if (std::strcmp(argv[i], "--port") == 0 && i + 1 < argc) {
      port = std::atoi(argv[++i]);
    } else if (argv[i][0] != '-') {
      file = argv[i];  // CSV file path
    }
  }

  bus::SpscBus<md::BookUpdate, 4096> bus;
  md::BookBuilder<10> book;
  pricing::BlackScholes bs;
  pricing::Instrument inst{1, 100.0, 0.5, true};
  pricing::PricingParams pp{0,false};

  httpmini::Server http(port);
  http.start();

  std::ifstream in(file);
  if (!in) { util::log_error("Failed to open sample_ticks.csv"); return 1; }

  std::string line;
  while (std::getline(in, line)) {
    if (line.empty() || line[0]=='#') continue;
    std::istringstream ss(line);
    std::string tok;
    md::BookUpdate u{};
    std::getline(ss, tok, ','); u.ts = { std::strtoll(tok.c_str(), nullptr, 10) };
    std::getline(ss, tok, ','); u.bid = std::atof(tok.c_str());
    std::getline(ss, tok, ','); u.bid_size = std::atoi(tok.c_str());
    std::getline(ss, tok, ','); u.ask = std::atof(tok.c_str());
    std::getline(ss, tok, ','); u.ask_size = std::atoi(tok.c_str());
    u.inst = {1}; u.level = 0;

    bus.publish(u);
    md::BookUpdate out;
    while (bus.subscribe(out)) {
      book.on_update(out);
      auto stats = book.stats();
      if (stats.mid <= 0.0) continue;
      pricing::MarketSnapshot mkt{stats.mid, 0.0, 0.0, 0.0, 0.20, {out.ts.value}};
      auto pr = bs.price(inst, mkt, pp);
      const double edge = pr.price - stats.mid;
      const int side = edge > 0.0 ? +1 : -1;
      const int qty = 1;
      util::set_snapshot((long long)out.ts.value, stats.mid, pr.price, edge);
      char buf[256];
      std::snprintf(buf, sizeof(buf), "rec: ts=%lld mid=%.4f model=%.3f edge=%.4f side=%s qty=%d",
                    (long long)out.ts.value, stats.mid, pr.price, edge, side>0?"BUY":"SELL", qty);
      util::log_info(buf);
    }
  }

  char server_msg[256];
  std::snprintf(server_msg, sizeof(server_msg), "Serving web UI at http://localhost:%d (Ctrl+C to exit)", port);
  util::log_info(server_msg);
  
  if (hold) {
    for(;;) {
      std::this_thread::sleep_for(std::chrono::seconds(1));
    }
  }
  return 0; // unreachable
}


