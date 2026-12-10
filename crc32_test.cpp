#include <gtest/gtest.h>

#include <cstdint>
#include <string>

#include "crc32.hpp"

namespace {

std::uint32_t crc_of(const std::string& s) {
    return shelfsense::crc32(reinterpret_cast<const std::uint8_t*>(s.data()), s.size());
}

}  // namespace

TEST(Crc32Test, KnownValueForStandardCheckString) {
    // 123456789 is the standard test input for CRC32, and its known answer is 0xCBF43926.
    EXPECT_EQ(crc_of("123456789"), 0xCBF43926u);
}

TEST(Crc32Test, EmptyInputGivesZero) {
    EXPECT_EQ(crc_of(""), 0u);
}

TEST(Crc32Test, ChangingOneCharacterChangesTheChecksum) {
    EXPECT_NE(crc_of("shelfsense"), crc_of("shelfsensf"));
}
