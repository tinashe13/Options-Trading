#include <cstdio>
#include <cmath>
#include "pricing/black_scholes/BlackScholes.hpp"

static bool approx(double a, double b, double eps) {
  return std::fabs(a-b) <= eps;
}

int main() {
  pricing::BlackScholes bs;
  pricing::Instrument inst{1, 100.0, 1.0, true};
  pricing::MarketSnapshot mkt{100.0, 0.0, 0.0, 0.0, 0.20, {0}};
  pricing::PricingParams params{0,false};
  auto res = bs.price(inst, mkt, params);
  if (!approx(res.price, 7.965567, 1e-3)) { std::printf("price=%.6f\n", res.price); return 1; }
  if (!approx(res.greeks.delta, 0.5398, 1e-3)) { std::printf("delta=%.6f\n", res.greeks.delta); return 2; }
  return 0;
}


