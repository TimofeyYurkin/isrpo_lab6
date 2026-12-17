#include <gtest/gtest.h>

#include <filesystem>

#include "bmp/bmp.h"
#include "test_utils.h"
#include "watermark/watermark.h"

namespace {

constexpr bmp::Pixel kWhite{255, 255, 255};
constexpr bmp::Pixel kBlack{0, 0, 0};
constexpr bmp::Pixel kGreen{0, 255, 0};
constexpr bmp::Pixel kRed{0, 0, 255};
constexpr bmp::Pixel kGray{100, 100, 100};

bool InRegion(std::int32_t x, std::int32_t y, std::int32_t left, std::int32_t top, std::int32_t size) {
    return x >= left && x < left + size && y >= top && y < top + size;
}

void ExpectOnlyRegionChanged(const bmp::Image& image, bmp::Pixel outside, bmp::Pixel inside,
                             std::int32_t left, std::int32_t top, std::int32_t size) {
    for (std::int32_t y = 0; y < image.height(); ++y) {
        for (std::int32_t x = 0; x < image.width(); ++x) {
            EXPECT_EQ(image.At(x, y), InRegion(x, y, left, top, size) ? inside : outside) << x << ' ' << y;
        }
    }
}

}

TEST(BlendPixel, UsesDefaultProportion) {
    const auto result = watermark::BlendPixel({100, 200, 0}, {200, 100, 255}, watermark::kDefaultAlpha);

    EXPECT_EQ(result, (bmp::Pixel{130, 170, 77}));
}

TEST(BlendPixel, DoesNotOverflow) {
    EXPECT_EQ(watermark::BlendPixel({200, 200, 200}, {100, 100, 100}, 0.5), (bmp::Pixel{150, 150, 150}));
    EXPECT_EQ(watermark::BlendPixel(kWhite, kWhite, 0.5), kWhite);
}

TEST(BlendPixel, WhiteLightensAndBlackDarkensByHalf) {
    EXPECT_EQ(watermark::BlendPixel(kGray, kWhite, 0.5), (bmp::Pixel{178, 178, 178}));
    EXPECT_EQ(watermark::BlendPixel(kGray, kBlack, 0.5), (bmp::Pixel{50, 50, 50}));
}

TEST(ApplyWatermark, SelfOverlayDoesNotChangeImage) {
    auto image = bmp::Image::Create(10, 10);
    ASSERT_TRUE(image);
    for (std::int32_t y = 0; y < 10; ++y) {
        for (std::int32_t x = 0; x < 10; ++x) {
            const auto value = static_cast<std::uint8_t>(x * 25 + y);
            image->Set(x, y, {value, value, value});
        }
    }
    const bmp::Image original = *image;

    ASSERT_TRUE(watermark::ApplyWatermark(*image, original));

    for (std::int32_t y = 0; y < 10; ++y) {
        for (std::int32_t x = 0; x < 10; ++x) {
            EXPECT_EQ(image->At(x, y), original.At(x, y));
        }
    }
}

TEST(ApplyWatermark, ChangesOnlyBottomRightRegion) {
    auto base = bmp::Image::Create(10, 10, kGreen);
    const auto mark = bmp::Image::Create(5, 5, kRed);
    ASSERT_TRUE(base && mark);

    ASSERT_TRUE(watermark::ApplyWatermark(*base, *mark));

    ExpectOnlyRegionChanged(*base, kGreen, {0, 179, 77}, 5, 5, 5);
}

TEST(ApplyWatermark, ChangesOnlyCentralRegion) {
    auto base = bmp::Image::Create(9, 9, kGreen);
    const auto mark = bmp::Image::Create(5, 5, kRed);
    ASSERT_TRUE(base && mark);

    ASSERT_TRUE(watermark::ApplyWatermark(*base, *mark, {watermark::Position::kCenter, 0.3}));

    ExpectOnlyRegionChanged(*base, kGreen, {0, 179, 77}, 2, 2, 5);
}

TEST(ApplyWatermark, SavedResultKeepsHeaderAndRegion) {
    auto base = bmp::Image::Create(7, 6, kGreen);
    const auto mark = bmp::Image::Create(3, 3, kRed);
    ASSERT_TRUE(base && mark);
    ASSERT_TRUE(watermark::ApplyWatermark(*base, *mark));
    const auto path = test_utils::TempPath("result.bmp");
    ASSERT_TRUE(base->Save(path));

    const auto loaded = bmp::Image::Load(path);

    ASSERT_TRUE(loaded);
    EXPECT_EQ(loaded->width(), 7);
    EXPECT_EQ(loaded->height(), 6);
    EXPECT_EQ(loaded->bits_per_pixel(), 24);
    ExpectOnlyRegionChanged(*loaded, kGreen, {0, 179, 77}, 4, 3, 3);
}

TEST(ApplyWatermark, RejectsLargerWatermark) {
    auto base = bmp::Image::Create(5, 5);
    const auto mark = bmp::Image::Create(6, 1);
    ASSERT_TRUE(base && mark);

    const auto result = watermark::ApplyWatermark(*base, *mark);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.error(), watermark::Error::kWatermarkTooLarge);
}

TEST(ApplyWatermark, RejectsInvalidAlpha) {
    auto base = bmp::Image::Create(5, 5);
    ASSERT_TRUE(base);
    const bmp::Image mark = *base;

    const auto result = watermark::ApplyWatermark(*base, mark, {watermark::Position::kCenter, 1.5});

    ASSERT_FALSE(result);
    EXPECT_EQ(result.error(), watermark::Error::kInvalidAlpha);
}

TEST(ApplyWatermark, MatchesExpectedFile) {
    const std::filesystem::path root = PROJECT_ROOT_DIR;
    auto base = bmp::Image::Load(root / "original" / "original.bmp");
    const auto mark = bmp::Image::Load(root / "original" / "watermark.bmp");
    ASSERT_TRUE(base && mark);
    ASSERT_TRUE(watermark::ApplyWatermark(*base, *mark));
    const auto path = test_utils::TempPath("actual.bmp");
    ASSERT_TRUE(base->Save(path));

    const std::string expected = test_utils::ReadFile(root / "examples" / "expected.bmp");

    ASSERT_FALSE(expected.empty());
    EXPECT_TRUE(test_utils::ReadFile(path) == expected);
}
