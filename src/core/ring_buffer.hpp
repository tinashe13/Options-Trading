#pragma once

#include <cstddef>
#include <cstdint>
#include <atomic>
#include <type_traits>

namespace core {

constexpr std::size_t cacheline_size = 64;

template<typename T, std::size_t CapacityPow2>
class SpscRingBuffer {
  static_assert((CapacityPow2 & (CapacityPow2 - 1)) == 0, "Capacity must be power of two");
  static_assert(std::is_trivially_copyable_v<T>, "T must be trivially copyable");

 public:
  SpscRingBuffer() noexcept : head_(0), pad1_{}, tail_(0), pad2_{} {}

  bool try_push(const T& v) noexcept {
    const std::size_t head = head_.load(std::memory_order_relaxed);
    const std::size_t next = (head + 1) & mask_;
    if (next == tail_.load(std::memory_order_acquire)) {
      return false; // full
    }
    buffer_[head] = v;
    head_.store(next, std::memory_order_release);
    return true;
  }

  bool try_pop(T& out) noexcept {
    const std::size_t tail = tail_.load(std::memory_order_relaxed);
    if (tail == head_.load(std::memory_order_acquire)) {
      return false; // empty
    }
    out = buffer_[tail];
    tail_.store((tail + 1) & mask_, std::memory_order_release);
    return true;
  }

  std::size_t capacity() const noexcept { return CapacityPow2; }

 private:
  alignas(cacheline_size) std::atomic<std::size_t> head_;
  char pad1_[cacheline_size - sizeof(std::atomic<std::size_t>)];
  alignas(cacheline_size) std::atomic<std::size_t> tail_;
  char pad2_[cacheline_size - sizeof(std::atomic<std::size_t>)];
  static constexpr std::size_t mask_ = CapacityPow2 - 1;
  T buffer_[CapacityPow2];
};

} // namespace core


