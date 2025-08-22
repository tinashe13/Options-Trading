#pragma once

#include <string>

namespace llm {

class IInsightsClient {
 public:
  virtual ~IInsightsClient() = default;
  virtual void publish_summary_async(const std::string& json_payload) noexcept = 0;
};

} // namespace llm


