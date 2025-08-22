#pragma once

#include <vector>
#include <strategy/IAlpha.hpp>

namespace strategy {

class Ranking : public IAlpha {
 public:
  void on_tick() noexcept override {}
};

} // namespace strategy


