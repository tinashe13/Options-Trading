#include "EngineRegistry.hpp"
#include "black_scholes/BlackScholes.hpp"

namespace pricing {

IPricer& EngineRegistry::default_bs() noexcept {
  static BlackScholes bs;
  return bs;
}

} // namespace pricing


