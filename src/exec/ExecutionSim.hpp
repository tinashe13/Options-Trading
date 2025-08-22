#pragma once

#include <exec/IExecutionLink.hpp>

namespace exec {

class ExecutionSim : public IExecutionLink {
 public:
  void send(const OrderRequest&) noexcept override {}
};

} // namespace exec


