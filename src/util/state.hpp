#pragma once

#include <atomic>
#include <cstdio>

namespace util {

struct UiSnapshot {
  std::atomic<long long> ts_ns{0};
  std::atomic<double> mid{0.0};
  std::atomic<double> model{0.0};
  std::atomic<double> edge{0.0};
};

inline UiSnapshot& global_snapshot() noexcept {
  static UiSnapshot s;
  return s;
}

inline void set_snapshot(long long ts, double mid, double model, double edge) noexcept {
  UiSnapshot& s = global_snapshot();
  s.ts_ns.store(ts, std::memory_order_relaxed);
  s.mid.store(mid, std::memory_order_relaxed);
  s.model.store(model, std::memory_order_relaxed);
  s.edge.store(edge, std::memory_order_relaxed);
}

inline void build_snapshot_json(char* buf, std::size_t cap) noexcept {
  UiSnapshot& s = global_snapshot();
  const long long ts = s.ts_ns.load(std::memory_order_relaxed);
  const double mid = s.mid.load(std::memory_order_relaxed);
  const double model = s.model.load(std::memory_order_relaxed);
  const double edge = s.edge.load(std::memory_order_relaxed);
  std::snprintf(buf, cap, "{\"ts_ns\":%lld,\"mid\":%.6f,\"model\":%.6f,\"edge\":%.6f}",
                (long long)ts, mid, model, edge);
}

} // namespace util


