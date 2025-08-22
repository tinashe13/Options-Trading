#pragma once

#include "core/ring_buffer.hpp"

namespace bus {

template<typename T, std::size_t CapacityPow2>
class SpscBus {
 public:
  bool publish(const T& v) noexcept { return q_.try_push(v); }
  bool subscribe(T& out) noexcept { return q_.try_pop(out); }
 private:
  core::SpscRingBuffer<T, CapacityPow2> q_{};
};

} // namespace bus


