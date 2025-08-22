#pragma once

#include <cstdint>
#include <array>
#include "core/types.hpp"

namespace pricing {

struct Greeks {
  double delta;
  double gamma;
  double theta;
  double vega;
  double rho;
};

struct PriceResult {
  double price;
  Greeks greeks;
  double confidence; // 0..1, optional meaning depends on engine
  const char* model_tag; // static string literal
};

struct Instrument {
  std::uint64_t instrument_id;
  double strike;
  double maturity_years;
  bool is_call;
};

struct MarketSnapshot {
  double spot;
  double rate;
  double borrow_rate;
  double dividend_yield;
  double vol;
  core::TimestampNs ts;
};

struct PricingParams {
  std::uint32_t mc_paths;
  bool use_sobol;
};

class IPricer {
 public:
  virtual ~IPricer() = default;
  virtual PriceResult price(const Instrument& inst,
                            const MarketSnapshot& mkt,
                            const PricingParams& params) noexcept = 0;
};

} // namespace pricing


