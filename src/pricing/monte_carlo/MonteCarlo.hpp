#pragma once

#include <cmath>
#include "pricing/IPricer.hpp"
#include "core/rng.hpp"

namespace pricing {

class MonteCarlo final : public IPricer {
 public:
  PriceResult price(const Instrument& inst,
                    const MarketSnapshot& mkt,
                    const PricingParams& params) noexcept override {
    const std::uint32_t paths = params.mc_paths > 0 ? params.mc_paths : 10000u;
    const double S0 = mkt.spot;
    const double K = inst.strike;
    const double T = inst.maturity_years;
    const double r = mkt.rate;
    const double q = mkt.dividend_yield;
    const double sigma = mkt.vol;
    const double drift = (r - q - 0.5*sigma*sigma) * T;
    const double volT = sigma * std::sqrt(T);

    core::Xoshiro256ss rng(1234567);
    double sum = 0.0;
    double sumsq = 0.0;
    constexpr double two_pi = 6.283185307179586476925286766559;
    for (std::uint32_t i=0;i<paths;i+=2) {
      const double u1 = rng.next_uniform01();
      const double u2 = rng.next_uniform01();
      const double R = std::sqrt(-2.0*std::log(u1 + 1e-16));
      const double z1 = R * std::cos(two_pi*u2);
      const double ST1 = S0 * std::exp(drift + volT*z1);
      const double ST2 = S0 * std::exp(drift - volT*z1); // antithetic
      const double payoff1 = inst.is_call ? std::max(0.0, ST1-K) : std::max(0.0, K-ST1);
      const double payoff2 = inst.is_call ? std::max(0.0, ST2-K) : std::max(0.0, K-ST2);
      sum += payoff1 + payoff2;
      sumsq += payoff1*payoff1 + payoff2*payoff2;
    }
    const double disc = std::exp(-r*T);
    const double mean_payoff = (sum / static_cast<double>(paths));
    const double mean = mean_payoff * disc;
    const double var = (sumsq / static_cast<double>(paths)) - mean_payoff*mean_payoff;
    const double stddev = std::sqrt(std::max(0.0, var));
    PriceResult res{};
    res.price = mean;
    res.greeks = Greeks{0,0,0,0,0};
    res.confidence = 1.0 / (1.0 + stddev);
    res.model_tag = "MC";
    return res;
  }
};

} // namespace pricing


