#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

#include "event.hpp"

namespace shelfsense {

// A record on disk looks like this:
//   [ length: 4 bytes ][ checksum: 4 bytes ][ payload: `length` bytes ]
constexpr std::size_t kHeaderSize = 8;
constexpr std::size_t kEventPayloadSize = 49;
constexpr std::size_t kRecordSize = kHeaderSize + kEventPayloadSize;

enum class DecodeStatus {
    Ok,           // a valid record was read
    Incomplete,   // not enough bytes yet (a torn write at the end of a log looks like this)
    BadLength,    // the length field is not what we expect
    BadChecksum,  // the bytes were damaged
    BadType,      // the event type number is unknown
};

struct DecodeResult {
    DecodeStatus status = DecodeStatus::Incomplete;
    Event event;
    std::size_t bytes_consumed = 0;  // how many bytes this record used (only when Ok)
};

// Turns an event into the bytes that will be written to the log.
std::vector<std::uint8_t> encode_record(const Event& event);

// Tries to read one record from the start of the given bytes.
DecodeResult decode_record(const std::uint8_t* data, std::size_t size);

}  // namespace shelfsense
