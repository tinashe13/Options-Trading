#pragma once

#include <cstdint>

namespace core {

struct Xoshiro256ss {
  std::uint64_t s[4];

  static inline std::uint64_t rotl(const std::uint64_t x, int k) noexcept {
    return (x << k) | (x >> (64 - k));
  }

  explicit Xoshiro256ss(std::uint64_t seed) noexcept {
    // SplitMix64 seeding
    std::uint64_t z = seed + 0x9E3779B97F4A7C15ULL;
    auto splitmix = [&]() noexcept {
      z += 0x9E3779B97F4A7C15ULL;
      std::uint64_t v = z;
      v = (v ^ (v >> 30)) * 0xBF58476D1CE4E5B9ULL;
      v = (v ^ (v >> 27)) * 0x94D049BB133111EBULL;
      return v ^ (v >> 31);
    };
    s[0] = splitmix();
    s[1] = splitmix();
    s[2] = splitmix();
    s[3] = splitmix();
  }

  inline std::uint64_t next() noexcept {
    const std::uint64_t result = rotl(s[1] * 5ULL, 7) * 9ULL;
    const std::uint64_t t = s[1] << 17;

    s[2] ^= s[0];
    s[3] ^= s[1];
    s[1] ^= s[2];
    s[0] ^= s[3];

    s[2] ^= t;
    s[3] = rotl(s[3], 45);

    return result;
  }

  inline double next_uniform01() noexcept {
    // Map 53 random bits to [0,1). Avoids type punning UB.
    const std::uint64_t u53 = next() >> 11; // keep top 53 bits
    return static_cast<double>(u53) * (1.0 / 9007199254740992.0); // 2^53
  }
};

// Very small Sobol sequence (base-2) generator for first dimension
struct Sobol1D {
  std::uint32_t i = 1;
  std::uint32_t x = 0;

  inline double next() noexcept {
    std::uint32_t c = __builtin_ctz(i);
    x ^= 0x80000000u >> c;
    i++;
    const double res = static_cast<double>(x) * (1.0/4294967296.0);
    return res;
  }
};

} // namespace core


