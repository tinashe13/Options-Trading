#pragma once

#include <cstdint>
#include "core/types.hpp"

namespace md {

struct Trade { core::InstrumentId inst; double price; int size; core::TimestampNs ts; };
struct Quote { core::InstrumentId inst; double bid; int bid_size; double ask; int ask_size; core::TimestampNs ts; };
struct BookUpdate { core::InstrumentId inst; int level; double bid; int bid_size; double ask; int ask_size; core::TimestampNs ts; };
struct InstrumentRefData { core::InstrumentId inst; double strike; bool is_call; double maturity_years; };

} // namespace md


