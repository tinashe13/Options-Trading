#pragma once

#include <cstdint>
#include <string>

namespace strategy {

struct Recommendation {
  std::uint64_t instrument_id;
  int side; // +1 buy, -1 sell
  int quantity;
  double expected_edge;
  double confidence;
  double expected_half_life_min;
};

class IAlpha {
 public:
  virtual ~IAlpha() = default;
  virtual void on_tick() noexcept = 0;
};

} // namespace strategy


