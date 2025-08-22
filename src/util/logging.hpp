#pragma once

#include <cstdio>

namespace util {

inline void log_info(const char* msg) noexcept {
  std::fputs(msg, stdout);
  std::fputc('\n', stdout);
}

inline void log_error(const char* msg) noexcept {
  std::fputs(msg, stderr);
  std::fputc('\n', stderr);
}

} // namespace util


