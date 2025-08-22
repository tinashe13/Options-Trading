#pragma once

#include <string>
#include <llm/IInsights.hpp>

namespace llm {

class InsightsService : public IInsightsClient {
 public:
  void publish_summary_async(const std::string&) noexcept override {
    // Stub: no-op
  }
};

} // namespace llm


