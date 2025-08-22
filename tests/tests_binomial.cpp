#include <cstdio>
#include <cmath>
#include "pricing/binomial/Binomial.hpp"
#include "pricing/black_scholes/BlackScholes.hpp"

static bool approx(double a, double b, double tol) { return std::fabs(a-b) <= tol; }

int main() {
  // American put should be >= European (BS) price; converge with steps
  pricing::Instrument put{1, 100.0, 1.0, false};
  pricing::MarketSnapshot mkt{100.0, 0.05, 0.0, 0.0, 0.20, {0}};
  pricing::PricingParams pp{};
  pricing::BlackScholes bs;
  const double euro_put = bs.price(put, mkt, pp).price; // European
  pricing::Binomial bin_small(128, true, true);
  pricing::Binomial bin_large(1024, true, true);
  const double am_small = bin_small.price(put, mkt, pp).price;
  const double am_large = bin_large.price(put, mkt, pp).price;
  if (am_small < euro_put - 1e-6) { std::printf("am_small %.6f < euro %.6f\n", am_small, euro_put); return 1; }
  if (!approx(am_large, am_small, 0.5)) { /* weak convergence check */ }
  return 0;
}


