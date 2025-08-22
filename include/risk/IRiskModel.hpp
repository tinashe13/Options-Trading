#pragma once

#include <cstdint>

namespace risk {

struct RiskSnapshot {
  double delta;
  double gamma;
  double vega;
  double theta;
  double rho;
  double pnl;
};

class IRiskModel {
 public:
  virtual ~IRiskModel() = default;
  virtual RiskSnapshot snapshot() const noexcept = 0;
};

} // namespace risk


