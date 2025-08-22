#pragma once

namespace md {

class FeedAdapter {
 public:
  virtual ~FeedAdapter() = default;
  virtual void start() noexcept = 0;
  virtual void stop() noexcept = 0;
};

} // namespace md


