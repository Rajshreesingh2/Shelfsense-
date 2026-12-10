#include <gtest/gtest.h>

#include <cstdint>
#include <vector>

#include "codec.hpp"
#include "crc32.hpp"
#include "event.hpp"

using shelfsense::DecodeStatus;
using shelfsense::Event;
using shelfsense::EventType;

namespace {

Event make_sample_event() {
    Event e;
    e.event_id = 1001;
    e.sequence = 7;
    e.timestamp_ms = 1765000000000ull;
    e.shop_id = 42;
    e.product_id = 9;
    e.type = EventType::Sale;
    e.quantity = -2;  // two units leave the shelf
    e.amount_paise = 3000;
    return e;
}

}  // namespace

TEST(CodecTest, EncodedRecordHasTheExpectedSize) {
    EXPECT_EQ(shelfsense::encode_record(make_sample_event()).size(), shelfsense::kRecordSize);
}

TEST(CodecTest, EncodeThenDecodeGivesTheSameEvent) {
    const Event original = make_sample_event();
    const auto bytes = shelfsense::encode_record(original);

    const auto result = shelfsense::decode_record(bytes.data(), bytes.size());

    EXPECT_EQ(result.status, DecodeStatus::Ok);
    EXPECT_TRUE(result.event == original);
    EXPECT_EQ(result.bytes_consumed, bytes.size());
}

TEST(CodecTest, EveryShorterPrefixIsIncomplete) {
    const auto bytes = shelfsense::encode_record(make_sample_event());

    // Cutting the record at any point must look "incomplete", like a torn write.
    for (std::size_t cut = 0; cut < bytes.size(); ++cut) {
        const auto result = shelfsense::decode_record(bytes.data(), cut);
        EXPECT_EQ(result.status, DecodeStatus::Incomplete) << "cut at " << cut;
    }
}

TEST(CodecTest, FlippingAnyPayloadBitIsDetected) {
    const auto original = shelfsense::encode_record(make_sample_event());

    for (std::size_t i = shelfsense::kHeaderSize; i < original.size(); ++i) {
        for (int bit = 0; bit < 8; ++bit) {
            auto damaged = original;
            damaged[i] = static_cast<std::uint8_t>(damaged[i] ^ (1u << bit));
            const auto result = shelfsense::decode_record(damaged.data(), damaged.size());
            EXPECT_EQ(result.status, DecodeStatus::BadChecksum) << "byte " << i << " bit " << bit;
        }
    }
}

TEST(CodecTest, WrongLengthFieldIsRejected) {
    auto bytes = shelfsense::encode_record(make_sample_event());
    bytes[0] = 7;  // the first header byte is the length; 7 is not the expected 49

    const auto result = shelfsense::decode_record(bytes.data(), bytes.size());

    EXPECT_EQ(result.status, DecodeStatus::BadLength);
}

TEST(CodecTest, UnknownEventTypeIsRejectedEvenWithAValidChecksum) {
    auto bytes = shelfsense::encode_record(make_sample_event());

    // The type byte sits 32 bytes into the payload. Change it, then fix the checksum so
    // that only the type check can catch the problem.
    bytes[shelfsense::kHeaderSize + 32] = 99;
    const std::uint32_t crc =
        shelfsense::crc32(bytes.data() + shelfsense::kHeaderSize, shelfsense::kEventPayloadSize);
    for (int i = 0; i < 4; ++i) {
        bytes[4 + i] = static_cast<std::uint8_t>((crc >> (8 * i)) & 0xFFu);
    }

    const auto result = shelfsense::decode_record(bytes.data(), bytes.size());

    EXPECT_EQ(result.status, DecodeStatus::BadType);
}

TEST(CodecTest, TwoRecordsBackToBackCanBothBeRead) {
    Event first = make_sample_event();
    Event second = make_sample_event();
    second.event_id = 1002;
    second.sequence = 8;

    auto bytes = shelfsense::encode_record(first);
    const auto more = shelfsense::encode_record(second);
    bytes.insert(bytes.end(), more.begin(), more.end());

    const auto r1 = shelfsense::decode_record(bytes.data(), bytes.size());
    ASSERT_EQ(r1.status, DecodeStatus::Ok);
    EXPECT_TRUE(r1.event == first);

    const auto r2 = shelfsense::decode_record(bytes.data() + r1.bytes_consumed,
                                              bytes.size() - r1.bytes_consumed);
    ASSERT_EQ(r2.status, DecodeStatus::Ok);
    EXPECT_TRUE(r2.event == second);
}
