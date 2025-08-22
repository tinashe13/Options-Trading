#pragma once

#include <chrono>
#include <cstdint>
#include "core/types.hpp"

namespace core {

struct Clock {
  static inline TimestampNs now_monotonic() noexcept {
    using namespace std::chrono;
    const auto n = time_point_cast<nanoseconds>(steady_clock::now()).time_since_epoch().count();
    return TimestampNs{static_cast<std::int64_t>(n)};
  }
};

struct MockClock {
  std::int64_t current_ns = 0;
  inline void set(std::int64_t ns) noexcept { current_ns = ns; }
  inline void advance(std::int64_t ns) noexcept { current_ns += ns; }
  inline TimestampNs now_monotonic() const noexcept { return TimestampNs{current_ns}; }
};

} // namespace core


