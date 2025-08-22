#pragma once

#include <cstdint>

namespace exec {

struct OrderRequest {
  std::uint64_t instrument_id;
  int side; // +1 buy, -1 sell
  int quantity;
  double price;
};

class IExecutionLink {
 public:
  virtual ~IExecutionLink() = default;
  virtual void send(const OrderRequest& req) noexcept = 0;
};

} // namespace exec


