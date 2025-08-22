#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <fstream>
#include <sstream>
#include "util/logging.hpp"
#include "bus/Bus.hpp"
#include "md/Messages.hpp"
#include "md/BookBuilder.hpp"
#include "pricing/black_scholes/BlackScholes.hpp"

int main(int argc, char** argv) {
  const char* file = argc > 1 ? argv[1] : "data/sample_ticks.csv";
  util::log_info("Replayer starting");
  std::ifstream in(file);
  if (!in) { util::log_error("Failed to open sample_ticks.csv"); return 1; }

  bus::SpscBus<md::BookUpdate, 1024> bus;
  md::BookBuilder<10> book;
  pricing::BlackScholes bs;
  pricing::Instrument inst{1, 100.0, 0.5, true};
  pricing::PricingParams pp{0,false};

  std::string line;
  // CSV: ts_ns,bid,bid_size,ask,ask_size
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
      if (stats.mid > 0.0) {
        pricing::MarketSnapshot mkt{stats.mid, 0.0, 0.0, 0.0, 0.20, {out.ts.value}};
        auto pr = bs.price(inst, mkt, pp);
        char buf[256];
        std::snprintf(buf, sizeof(buf), "ts=%lld mid=%.4f price=%.4f delta=%.4f", (long long)out.ts.value, stats.mid, pr.price, pr.greeks.delta);
        util::log_info(buf);
      }
    }
  }

  util::log_info("Replayer done");
  return 0;
}


