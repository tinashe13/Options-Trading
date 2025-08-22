#pragma once

#include <cstddef>
#include "core/fixed_vector.hpp"
#include "md/Messages.hpp"

namespace md {

struct BookStats { double best_bid; double best_ask; double mid; double spread; };

template<std::size_t NLevels>
class BookBuilder {
 public:
  BookBuilder() noexcept { clear(); }
  void on_update(const BookUpdate& u) noexcept {
    if (u.level >= 0 && static_cast<std::size_t>(u.level) < NLevels) {
      bids_[u.level] = u.bid; bid_sizes_[u.level] = u.bid_size;
      asks_[u.level] = u.ask; ask_sizes_[u.level] = u.ask_size;
      recompute();
    }
  }
  const BookStats& stats() const noexcept { return stats_; }
  void clear() noexcept {
    for (std::size_t i=0;i<NLevels;i++) { bids_[i]=0; asks_[i]=0; bid_sizes_[i]=0; ask_sizes_[i]=0; }
    stats_ = BookStats{0,0,0,0};
  }
 private:
  void recompute() noexcept {
    double bb=0, ba=0;
    for (std::size_t i=0;i<NLevels;i++) { if (bids_[i]>bb) bb=bids_[i]; if (ba==0|| (asks_[i]>0 && asks_[i]<ba)) ba=asks_[i]; }
    const double mid = (bb>0 && ba>0) ? 0.5*(bb+ba) : 0.0;
    stats_ = BookStats{bb,ba,mid, (bb>0 && ba>0) ? (ba-bb) : 0.0};
  }
  double bids_[NLevels];
  double asks_[NLevels];
  int bid_sizes_[NLevels];
  int ask_sizes_[NLevels];
  BookStats stats_{};
};

} // namespace md


