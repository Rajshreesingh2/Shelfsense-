#include <gtest/gtest.h>

#include "money.hpp"

TEST(MoneyTest, OneRupeeIsHundredPaise) {
    EXPECT_EQ(shelfsense::rupees_to_paise(1), 100);
}

TEST(MoneyTest, ZeroRupeesIsZeroPaise) {
    EXPECT_EQ(shelfsense::rupees_to_paise(0), 0);
}

TEST(MoneyTest, LargerAmountConvertsExactly) {
    EXPECT_EQ(shelfsense::rupees_to_paise(250), 25000);
}
