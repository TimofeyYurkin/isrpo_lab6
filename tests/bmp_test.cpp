#include <gtest/gtest.h>

#include <string>

#include "bmp/bmp.h"
#include "test_utils.h"

namespace {

std::string SavedImage(std::int32_t width, std::int32_t height) {
    const auto path = test_utils::TempPath("source.bmp");
    const auto image = bmp::Image::Create(width, height, {1, 2, 3});
    EXPECT_TRUE(image && image->Save(path));
    return test_utils::ReadFile(path);
}

void ExpectLoadError(const std::string& content, bmp::Error expected) {
    const auto path = test_utils::TempPath("broken.bmp");
    test_utils::WriteFile(path, content);

    const auto image = bmp::Image::Load(path);

    ASSERT_FALSE(image);
    EXPECT_EQ(image.error(), expected);
}

}

TEST(Bmp, SavesCorrectHeaderAndPadding) {
    const std::string content = SavedImage(3, 2);

    ASSERT_EQ(content.size(), 54U + 2U * 12U);
    EXPECT_EQ(content.substr(0, 2), "BM");
    EXPECT_EQ(content[2], 78);
    EXPECT_EQ(content[10], 54);
    EXPECT_EQ(content[14], 40);
    EXPECT_EQ(content[18], 3);
    EXPECT_EQ(content[22], 2);
    EXPECT_EQ(content[28], 24);
    EXPECT_EQ(content[34], 24);
    EXPECT_EQ(content.substr(63, 3), std::string(3, '\0'));
}

TEST(Bmp, RoundTripsDifferentPaddings) {
    for (std::int32_t width = 1; width <= 5; ++width) {
        const auto path = test_utils::TempPath("image.bmp");
        auto image = bmp::Image::Create(width, 3);
        ASSERT_TRUE(image);
        image->Set(0, 0, {10, 20, 30});
        image->Set(width - 1, 2, {40, 50, 60});
        ASSERT_TRUE(image->Save(path));

        const auto loaded = bmp::Image::Load(path);

        ASSERT_TRUE(loaded);
        EXPECT_EQ(loaded->width(), width);
        EXPECT_EQ(loaded->height(), 3);
        EXPECT_EQ(loaded->bits_per_pixel(), 24);
        EXPECT_EQ(loaded->At(0, 0), image->At(0, 0));
        EXPECT_EQ(loaded->At(width - 1, 2), image->At(width - 1, 2));
    }
}

TEST(Bmp, StoresRowsBottomUp) {
    const auto path = test_utils::TempPath("image.bmp");
    auto image = bmp::Image::Create(1, 2);
    ASSERT_TRUE(image);
    image->Set(0, 1, {7, 8, 9});
    ASSERT_TRUE(image->Save(path));

    EXPECT_EQ(test_utils::ReadFile(path).substr(54, 3), "\x07\x08\x09");
}

TEST(Bmp, LoadsTopDownImage) {
    std::string content = SavedImage(1, 2);
    content.replace(22, 4, "\xFE\xFF\xFF\xFF", 4);
    content[54] = 100;
    const auto path = test_utils::TempPath("top_down.bmp");
    test_utils::WriteFile(path, content);

    const auto image = bmp::Image::Load(path);

    ASSERT_TRUE(image);
    EXPECT_EQ(image->height(), 2);
    EXPECT_EQ(image->At(0, 0).blue, 100);
}

TEST(Bmp, ReportsMissingFile) {
    const auto image = bmp::Image::Load(test_utils::TempPath("missing.bmp"));

    ASSERT_FALSE(image);
    EXPECT_EQ(image.error(), bmp::Error::kFileNotFound);
}

TEST(Bmp, RejectsBadSignature) {
    std::string content = SavedImage(2, 2);
    content[0] = 'X';
    ExpectLoadError(content, bmp::Error::kBadSignature);
}

TEST(Bmp, RejectsTruncatedFiles) {
    const std::string content = SavedImage(4, 4);
    ExpectLoadError("", bmp::Error::kTruncated);
    ExpectLoadError(content.substr(0, 30), bmp::Error::kTruncated);
    ExpectLoadError(content.substr(0, content.size() - 1), bmp::Error::kTruncated);
}

TEST(Bmp, RejectsUnsupportedFormats) {
    const std::string content = SavedImage(2, 2);

    std::string header = content;
    header[14] = 12;
    ExpectLoadError(header, bmp::Error::kUnsupportedHeader);

    std::string depth = content;
    depth[28] = 32;
    ExpectLoadError(depth, bmp::Error::kUnsupportedBitDepth);

    std::string compression = content;
    compression[30] = 1;
    ExpectLoadError(compression, bmp::Error::kUnsupportedCompression);

    std::string offset = content;
    offset[10] = 10;
    ExpectLoadError(offset, bmp::Error::kInvalidOffset);

    std::string dimensions = content;
    dimensions[18] = 0;
    ExpectLoadError(dimensions, bmp::Error::kInvalidDimensions);
}

TEST(Bmp, RejectsInvalidSizeOnCreate) {
    EXPECT_FALSE(bmp::Image::Create(0, 5));
    EXPECT_FALSE(bmp::Image::Create(5, -1));
}

TEST(Bmp, ReportsUnwritablePath) {
    const auto image = bmp::Image::Create(1, 1);
    ASSERT_TRUE(image);

    const auto result = image->Save(test_utils::TempPath("no_such_dir") / "result.bmp");

    ASSERT_FALSE(result);
    EXPECT_EQ(result.error(), bmp::Error::kOpenFailed);
}
