#pragma once

#include <cstddef>
#include <cstdint>

namespace shelfsense {

// CRC32: a short "stamp" computed from bytes. If even one bit of the bytes changes,
// the stamp changes, so we can detect damaged data.
std::uint32_t crc32(const std::uint8_t* data, std::size_t size);

}  // namespace shelfsense
