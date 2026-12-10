#include "codec.hpp"

#include "crc32.hpp"

namespace shelfsense {

namespace {

// We write numbers one byte at a time, smallest byte first ("little-endian").
// This gives the same bytes on every computer.
void put_u32(std::vector<std::uint8_t>& out, std::uint32_t value) {
    for (int i = 0; i < 4; ++i) {
        out.push_back(static_cast<std::uint8_t>((value >> (8 * i)) & 0xFFu));
    }
}

void put_u64(std::vector<std::uint8_t>& out, std::uint64_t value) {
    for (int i = 0; i < 8; ++i) {
        out.push_back(static_cast<std::uint8_t>((value >> (8 * i)) & 0xFFu));
    }
}

std::uint32_t get_u32(const std::uint8_t* p) {
    std::uint32_t value = 0;
    for (int i = 0; i < 4; ++i) {
        value |= static_cast<std::uint32_t>(p[i]) << (8 * i);
    }
    return value;
}

std::uint64_t get_u64(const std::uint8_t* p) {
    std::uint64_t value = 0;
    for (int i = 0; i < 8; ++i) {
        value |= static_cast<std::uint64_t>(p[i]) << (8 * i);
    }
    return value;
}

bool is_known_type(std::uint8_t t) {
    return t == static_cast<std::uint8_t>(EventType::StockIn) ||
           t == static_cast<std::uint8_t>(EventType::Sale) ||
           t == static_cast<std::uint8_t>(EventType::Adjustment);
}

}  // namespace

std::vector<std::uint8_t> encode_record(const Event& e) {
    // Step 1: build the payload (the event itself).
    std::vector<std::uint8_t> payload;
    payload.reserve(kEventPayloadSize);
    put_u64(payload, e.event_id);
    put_u64(payload, e.sequence);
    put_u64(payload, e.timestamp_ms);
    put_u32(payload, e.shop_id);
    put_u32(payload, e.product_id);
    payload.push_back(static_cast<std::uint8_t>(e.type));
    put_u64(payload, static_cast<std::uint64_t>(e.quantity));
    put_u64(payload, static_cast<std::uint64_t>(e.amount_paise));

    // Step 2: put the header (length and checksum) in front of it.
    std::vector<std::uint8_t> record;
    record.reserve(kHeaderSize + payload.size());
    put_u32(record, static_cast<std::uint32_t>(payload.size()));
    put_u32(record, crc32(payload.data(), payload.size()));
    record.insert(record.end(), payload.begin(), payload.end());
    return record;
}

DecodeResult decode_record(const std::uint8_t* data, std::size_t size) {
    DecodeResult result;

    // Not even a full header yet.
    if (size < kHeaderSize) {
        result.status = DecodeStatus::Incomplete;
        return result;
    }

    const std::uint32_t length = get_u32(data);
    const std::uint32_t expected_crc = get_u32(data + 4);

    // Our events are always the same size, so any other length means damage.
    if (length != kEventPayloadSize) {
        result.status = DecodeStatus::BadLength;
        return result;
    }

    // The header says more bytes should follow than we actually have.
    if (size < kHeaderSize + length) {
        result.status = DecodeStatus::Incomplete;
        return result;
    }

    const std::uint8_t* payload = data + kHeaderSize;
    if (crc32(payload, length) != expected_crc) {
        result.status = DecodeStatus::BadChecksum;
        return result;
    }

    if (!is_known_type(payload[32])) {
        result.status = DecodeStatus::BadType;
        return result;
    }

    Event e;
    e.event_id = get_u64(payload);
    e.sequence = get_u64(payload + 8);
    e.timestamp_ms = get_u64(payload + 16);
    e.shop_id = get_u32(payload + 24);
    e.product_id = get_u32(payload + 28);
    e.type = static_cast<EventType>(payload[32]);
    e.quantity = static_cast<std::int64_t>(get_u64(payload + 33));
    e.amount_paise = static_cast<std::int64_t>(get_u64(payload + 41));

    result.status = DecodeStatus::Ok;
    result.event = e;
    result.bytes_consumed = kHeaderSize + length;
    return result;
}

}  // namespace shelfsense
