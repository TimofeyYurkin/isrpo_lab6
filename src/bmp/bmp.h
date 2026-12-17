#pragma once

#include <cstddef>
#include <cstdint>
#include <expected>
#include <filesystem>
#include <vector>

namespace bmp {

struct Pixel {
    std::uint8_t blue = 0;
    std::uint8_t green = 0;
    std::uint8_t red = 0;

    bool operator==(const Pixel&) const = default;
};

enum class Error {
    kFileNotFound,
    kOpenFailed,
    kTruncated,
    kBadSignature,
    kUnsupportedHeader,
    kUnsupportedBitDepth,
    kUnsupportedCompression,
    kInvalidDimensions,
    kInvalidOffset,
    kWriteFailed,
};

class Image {
public:
    static std::expected<Image, Error> Create(std::int32_t width, std::int32_t height, Pixel fill = {});
    static std::expected<Image, Error> Load(const std::filesystem::path& path);

    std::expected<void, Error> Save(const std::filesystem::path& path) const;

    std::int32_t width() const;
    std::int32_t height() const;
    std::uint16_t bits_per_pixel() const;

    Pixel At(std::int32_t x, std::int32_t y) const;
    void Set(std::int32_t x, std::int32_t y, Pixel pixel);

private:
    Image(std::int32_t width, std::int32_t height, Pixel fill);

    std::size_t IndexOf(std::int32_t x, std::int32_t y) const;

    std::int32_t width_;
    std::int32_t height_;
    std::uint16_t bits_per_pixel_;
    std::vector<Pixel> pixels_;
};

}  // namespace bmp
