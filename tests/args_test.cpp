#include <gtest/gtest.h>

#include <vector>

#include "args/args.h"

namespace {

std::expected<args::Options, args::Error> ParseArguments(std::vector<const char*> arguments) {
    arguments.insert(arguments.begin(), "watermark");
    return args::Parse(static_cast<int>(arguments.size()), arguments.data());
}

void ExpectError(const std::vector<const char*>& arguments, args::ErrorCode code) {
    const auto options = ParseArguments(arguments);

    ASSERT_FALSE(options);
    EXPECT_EQ(options.error().code, code);
}

}

TEST(Args, ParsesPathsWithDefaults) {
    const auto options = ParseArguments({"a.bmp", "b.bmp", "c.bmp"});

    ASSERT_TRUE(options);
    EXPECT_EQ(options->input, "a.bmp");
    EXPECT_EQ(options->watermark, "b.bmp");
    EXPECT_EQ(options->output, "c.bmp");
    EXPECT_EQ(options->settings.position, watermark::Position::kBottomRight);
    EXPECT_DOUBLE_EQ(options->settings.alpha, watermark::kDefaultAlpha);
}

TEST(Args, ParsesOptions) {
    const auto options = ParseArguments({"--position", "center", "a", "b", "c", "--alpha", "0.5"});

    ASSERT_TRUE(options);
    EXPECT_EQ(options->settings.position, watermark::Position::kCenter);
    EXPECT_DOUBLE_EQ(options->settings.alpha, 0.5);
}

TEST(Args, ParsesHelp) {
    const auto options = ParseArguments({"--help"});

    ASSERT_TRUE(options);
    EXPECT_TRUE(options->show_help);
}

TEST(Args, ReportsErrors) {
    ExpectError({}, args::ErrorCode::kNoArguments);
    ExpectError({"a", "b"}, args::ErrorCode::kWrongPathCount);
    ExpectError({"a", "b", "c", "d"}, args::ErrorCode::kWrongPathCount);
    ExpectError({"--wrong"}, args::ErrorCode::kUnknownOption);
    ExpectError({"--alpha"}, args::ErrorCode::kMissingValue);
    ExpectError({"--alpha", "2"}, args::ErrorCode::kInvalidAlpha);
    ExpectError({"--alpha", "0.5x"}, args::ErrorCode::kInvalidAlpha);
    ExpectError({"--alpha", "nan"}, args::ErrorCode::kInvalidAlpha);
    ExpectError({"--position", "left"}, args::ErrorCode::kInvalidPosition);
}
