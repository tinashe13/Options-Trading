#pragma once

#include <cmath>
#include <algorithm>
#include "pricing/IPricer.hpp"

namespace pricing {

class Binomial final : public IPricer {
 public:
  struct Params { std::uint32_t steps; bool crr; bool american; };
  explicit Binomial(std::uint32_t steps=256, bool crr=true, bool american=true)
    : steps_(steps), crr_(crr), american_(american) {}

  PriceResult price(const Instrument& inst,
                    const MarketSnapshot& mkt,
                    const PricingParams&) noexcept override {
    const double S = mkt.spot;
    const double K = inst.strike;
    const double T = inst.maturity_years;
    const double r = mkt.rate;
    const double q = mkt.dividend_yield;
    const double sigma = mkt.vol;
    const double dt = T/static_cast<double>(steps_);
    double u,d,p;
    if (crr_) {
      const double v = sigma*std::sqrt(dt);
      u = std::exp(v); d = 1.0/u; p = (std::exp((r-q)*dt)-d)/(u-d);
    } else {
      const double m = (r-q-0.5*sigma*sigma)*dt;
      const double v = sigma*std::sqrt(dt);
      u = std::exp(m+v); d = std::exp(m-v); p = 0.5;
    }
    const double df = std::exp(-r*dt);

    // Price via backward induction (European or American)
    // For brevity: small fixed buffer (not for very large steps)
    static constexpr std::size_t MAXN = 8192;
    const std::size_t N = steps_ + 1;
    static double vbuf[MAXN];
    if (N > MAXN) {
      PriceResult err{}; err.price = 0.0; err.greeks = Greeks{0,0,0,0,0}; err.model_tag = "BIN"; return err;
    }
    for (std::size_t i=0;i<N;i++) {
      const double ST = S * std::pow(u, static_cast<double>(i)) * std::pow(d, static_cast<double>(steps_-i));
      vbuf[i] = inst.is_call ? std::max(0.0, ST-K) : std::max(0.0, K-ST);
    }
    for (std::size_t step=steps_; step>0; --step) {
      for (std::size_t i=0;i<step;i++) {
        const double cont = df*(p*vbuf[i+1] + (1.0-p)*vbuf[i]);
        if (american_) {
          const double ST = S * std::pow(u, static_cast<double>(i)) * std::pow(d, static_cast<double>(step-1-i));
          const double intrinsic = inst.is_call ? std::max(0.0, ST-K) : std::max(0.0, K-ST);
          vbuf[i] = std::max(cont, intrinsic);
        } else {
          vbuf[i] = cont;
        }
      }
    }
    PriceResult res{};
    res.price = vbuf[0];
    res.greeks = Greeks{0,0,0,0,0};
    res.confidence = 1.0;
    res.model_tag = "BIN";
    return res;
  }

 private:
  std::uint32_t steps_;
  bool crr_;
  bool american_;
};

} // namespace pricing


