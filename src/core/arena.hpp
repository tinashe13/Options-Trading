#pragma once

#include <cstddef>
#include <cstdint>
#include <new>

namespace core {

class Arena {
 public:
  explicit Arena(void* buffer, std::size_t size_bytes) noexcept
      : base_(reinterpret_cast<std::uintptr_t>(buffer)),
        size_(size_bytes),
        offset_(0) {}

  Arena(const Arena&) = delete;
  Arena& operator=(const Arena&) = delete;

  void* allocate(std::size_t size, std::size_t alignment) noexcept {
    const std::uintptr_t current = base_ + offset_;
    const std::uintptr_t aligned = (current + (alignment - 1)) & ~(alignment - 1);
    const std::size_t new_offset = static_cast<std::size_t>(aligned - base_) + size;
    if (new_offset > size_) return nullptr;
    offset_ = new_offset;
    return reinterpret_cast<void*>(aligned);
  }

  void reset() noexcept { offset_ = 0; }

  std::size_t used() const noexcept { return offset_; }
  std::size_t capacity() const noexcept { return size_; }

 private:
  std::uintptr_t base_;
  std::size_t size_;
  std::size_t offset_;
};

template<typename T>
class ArenaAllocator {
 public:
  using value_type = T;
  explicit ArenaAllocator(Arena& arena) noexcept : arena_(&arena) {}
  template<class U> ArenaAllocator(const ArenaAllocator<U>& other) noexcept : arena_(other.arena_) {}

  T* allocate(std::size_t n) noexcept {
    void* p = arena_->allocate(n * sizeof(T), alignof(T));
    return static_cast<T*>(p);
  }
  void deallocate(T*, std::size_t) noexcept {}

  template<class U>
  struct rebind { using other = ArenaAllocator<U>; };

  Arena* arena_;
};

template<class T, class U>
inline bool operator==(const ArenaAllocator<T>& a, const ArenaAllocator<U>& b) noexcept { return a.arena_ == b.arena_; }
template<class T, class U>
inline bool operator!=(const ArenaAllocator<T>& a, const ArenaAllocator<U>& b) noexcept { return !(a == b); }

} // namespace core


