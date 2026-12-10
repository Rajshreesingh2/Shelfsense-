#pragma once

#include <cstdint>

namespace shelfsense {

enum class EventType : std::uint8_t {
    StockIn = 1,
    Sale = 2,
    Adjustment = 3,
};

// One thing that happened in a shop. Events are never edited or deleted.
struct Event {
    std::uint64_t event_id = 0;      // unique receipt number, used to detect retries
    std::uint64_t sequence = 0;      // position in the shop's log, assigned by the server
    std::uint64_t timestamp_ms = 0;  // when it happened (milliseconds)
    std::uint32_t shop_id = 0;
    std::uint32_t product_id = 0;
    EventType type = EventType::StockIn;
    std::int64_t quantity = 0;      // in the smallest unit (pieces, grams, ...)
    std::int64_t amount_paise = 0;  // money, always whole paise
};

inline bool operator==(const Event& a, const Event& b) {
    return a.event_id == b.event_id && a.sequence == b.sequence &&
           a.timestamp_ms == b.timestamp_ms && a.shop_id == b.shop_id &&
           a.product_id == b.product_id && a.type == b.type && a.quantity == b.quantity &&
           a.amount_paise == b.amount_paise;
}

}  // namespace shelfsense
