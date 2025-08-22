#pragma once

#include <cstdint>

namespace core {

struct InstrumentId { std::uint64_t value; };
struct VenueId { std::uint32_t value; };
struct OrderId { std::uint64_t value; };
struct TimestampNs { std::int64_t value; };

} // namespace core


