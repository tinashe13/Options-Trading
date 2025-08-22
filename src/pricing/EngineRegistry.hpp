#pragma once

#include <memory>
#include "pricing/IPricer.hpp"

namespace pricing {

class EngineRegistry {
 public:
  static IPricer& default_bs() noexcept;
};

} // namespace pricing


