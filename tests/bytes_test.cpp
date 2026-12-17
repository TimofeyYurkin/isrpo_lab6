#include <gtest/gtest.h>

#include <sstream>
#include <string>

#include "bytes/bytes.h"

TEST(Bytes, WritesLittleEndian) {
    std::ostringstream output;

    ASSERT_TRUE(bytes::Write4B(output, 0x01020304U));

    EXPECT_EQ(output.str(), std::string("\x04\x03\x02\x01", 4));
}

TEST(Bytes, RoundTripsAllSizes) {
    std::stringstream stream;
    ASSERT_TRUE(bytes::Write1B(stream, 0xFEU));
    ASSERT_TRUE(bytes::Write2B(stream, 0xBEEFU));
    ASSERT_TRUE(bytes::Write4B(stream, 0xDEADBEEFU));
    ASSERT_TRUE(bytes::Write8B(stream, 0x0123456789ABCDEFULL));

    EXPECT_EQ(bytes::Read1B(stream), 0xFEU);
    EXPECT_EQ(bytes::Read2B(stream), 0xBEEFU);
    EXPECT_EQ(bytes::Read4B(stream), 0xDEADBEEFU);
    EXPECT_EQ(bytes::Read8B(stream), 0x0123456789ABCDEFULL);
}

TEST(Bytes, ReportsUnexpectedEnd) {
    std::istringstream input("ab");

    const auto value = bytes::Read4B(input);

    ASSERT_FALSE(value);
    EXPECT_EQ(value.error(), bytes::Error::kUnexpectedEnd);
}

TEST(Bytes, ReportsWriteFailure) {
    std::ostringstream output;
    output.setstate(std::ios::badbit);

    const auto result = bytes::Write2B(output, 1U);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.error(), bytes::Error::kWriteFailed);
}
