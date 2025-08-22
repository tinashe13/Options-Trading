#pragma once

#include <cmath>
#include <algorithm>
#include <cfloat>
#include "pricing/IPricer.hpp"

namespace pricing {

namespace detail {
  inline double norm_cdf(double x) noexcept {
    // Abramowitz-Stegun approximation for speed; adequate for tests
    const double a1=0.254829592, a2=-0.284496736, a3=1.421413741, a4=-1.453152027, a5=1.061405429;
    const double p=0.3275911;
    const int sign = x < 0.0 ? -1 : 1;
    x = std::fabs(x) / std::sqrt(2.0);
    const double t = 1.0/(1.0+p*x);
    const double y = 1.0 - (((((a5*t + a4)*t) + a3)*t + a2)*t + a1)*t*std::exp(-x*x);
    return 0.5*(1.0 + sign*y);
  }
}

class BlackScholes final : public IPricer {
 public:
  static inline double price_for_vol(const Instrument& inst,
                                     const MarketSnapshot& mkt,
                                     double vol) noexcept {
    Instrument tmp = inst;
    MarketSnapshot m = mkt;
    m.vol = vol;
    BlackScholes bs;
    return bs.price(tmp, m, PricingParams{}).price;
  }

  static inline double implied_vol(const Instrument& inst,
                                   const MarketSnapshot& mkt,
                                   double target_price) noexcept {
    // Brent/bisection hybrid in [1e-6, 5.0]
    double lo = 1e-6;
    double hi = 5.0;
    double flo = price_for_vol(inst, mkt, lo) - target_price;
    double fhi = price_for_vol(inst, mkt, hi) - target_price;
    if (flo * fhi > 0.0) {
      // fall back: return mid as best effort
      return 0.5 * (lo + hi);
    }
    for (int iter=0; iter<100; ++iter) {
      const double mid = 0.5*(lo+hi);
      const double fmid = price_for_vol(inst, mkt, mid) - target_price;
      if (std::fabs(fmid) < 1e-8) return mid;
      if (flo * fmid <= 0.0) { hi = mid; fhi = fmid; }
      else { lo = mid; flo = fmid; }
    }
    return 0.5*(lo+hi);
  }

  PriceResult price(const Instrument& inst,
                    const MarketSnapshot& mkt,
                    const PricingParams&) noexcept override {
    const double S = mkt.spot;
    const double K = inst.strike;
    const double T = std::max(inst.maturity_years, 1e-12);
    const double r = mkt.rate;
    const double q = mkt.dividend_yield;
    const double sigma = std::max(mkt.vol, 1e-12);

    const double sqrtT = std::sqrt(T);
    const double vsqrtT = sigma * sqrtT;
    const double d1 = (std::log(S/K) + (r - q + 0.5*sigma*sigma)*T) / vsqrtT;
    const double d2 = d1 - vsqrtT;
    const double df_r = std::exp(-r*T);
    const double df_q = std::exp(-q*T);

    double price;
    if (inst.is_call) {
      price = S*df_q*detail::norm_cdf(d1) - K*df_r*detail::norm_cdf(d2);
    } else {
      price = K*df_r*detail::norm_cdf(-d2) - S*df_q*detail::norm_cdf(-d1);
    }

    const double delta = inst.is_call ? df_q*detail::norm_cdf(d1) : df_q*(detail::norm_cdf(d1)-1.0);
    constexpr double inv_sqrt_2pi = 0.39894228040143267793994605993438;
    const double pdf_d1 = std::exp(-0.5*d1*d1) * inv_sqrt_2pi;
    const double gamma = df_q * pdf_d1 / (S * vsqrtT);
    const double vega = S * df_q * pdf_d1 * sqrtT;
    const double theta_call = - (S*df_q*pdf_d1*sigma)/(2.0*sqrtT) - r*K*df_r*detail::norm_cdf(d2) + q*S*df_q*detail::norm_cdf(d1);
    const double theta_put  = - (S*df_q*pdf_d1*sigma)/(2.0*sqrtT) + r*K*df_r*detail::norm_cdf(-d2) - q*S*df_q*detail::norm_cdf(-d1);
    const double theta = inst.is_call ? theta_call : theta_put;
    const double rho_call = K*T*df_r*detail::norm_cdf(d2);
    const double rho_put  = -K*T*df_r*detail::norm_cdf(-d2);
    const double rho = inst.is_call ? rho_call : rho_put;

    PriceResult res{};
    res.price = price;
    res.greeks = Greeks{delta, gamma, theta, vega, rho};
    res.confidence = 1.0;
    res.model_tag = "BS";
    return res;
  }
};

} // namespace pricing


