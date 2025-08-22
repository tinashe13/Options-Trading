#pragma once

#include <cstddef>
#include <type_traits>

namespace core {

template<typename T, std::size_t Capacity>
class FixedVector {
 public:
  FixedVector() noexcept : size_(0) {}

  bool push_back(const T& v) noexcept {
    if (size_ >= Capacity) return false;
    data_[size_++] = v;
    return true;
  }

  void clear() noexcept { size_ = 0; }
  std::size_t size() const noexcept { return size_; }
  constexpr std::size_t capacity() const noexcept { return Capacity; }

  T& operator[](std::size_t i) noexcept { return data_[i]; }
  const T& operator[](std::size_t i) const noexcept { return data_[i]; }

  T* begin() noexcept { return data_; }
  T* end() noexcept { return data_ + size_; }
  const T* begin() const noexcept { return data_; }
  const T* end() const noexcept { return data_ + size_; }

 private:
  T data_[Capacity];
  std::size_t size_;
};

} // namespace core


