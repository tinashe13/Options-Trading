#include <cstdio>
#include <cmath>
#include "pricing/black_scholes/BlackScholes.hpp"
#include "pricing/monte_carlo/MonteCarlo.hpp"

static bool approx(double a, double b, double tol) { return std::fabs(a-b) <= tol; }

int main() {
  pricing::Instrument inst{1, 100.0, 1.0, true};
  pricing::MarketSnapshot mkt{100.0, 0.0, 0.0, 0.0, 0.20, {0}};
  pricing::PricingParams p{}
;  p.mc_paths = 200000;
  pricing::BlackScholes bs;
  pricing::MonteCarlo mc;
  const double bs_price = bs.price(inst, mkt, p).price;
  const double mc_price = mc.price(inst, mkt, p).price;
  if (!approx(mc_price, bs_price, 0.05)) { std::printf("mc=%.6f bs=%.6f\n", mc_price, bs_price); return 1; }
  return 0;
}


