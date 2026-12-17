#include "bmp/bmp.h"

#include <cassert>
#include <fstream>
#include <system_error>

#include "bytes/bytes.h"

namespace bmp {

namespace {

constexpr std::uint16_t kSignature = 0x4D42;

constexpr std::uint32_t kFileHeaderSize = 14;
constexpr std::uint32_t kInfoHeaderSize = 40;
constexpr std::uint32_t kPixelDataOffset = kFileHeaderSize + kInfoHeaderSize;

constexpr std::uint16_t kPlanes = 1;
constexpr std::uint16_t kBitsPerPixel = 24;
constexpr std::uint32_t kNoCompression = 0;
constexpr std::uint32_t kPixelsPerMeter = 2835;
constexpr std::int64_t kBytesPerPixel = 3;
constexpr std::int64_t kRowAlignment = 4;
constexpr std::int64_t kMaxPixelCount = 100'000'000;

struct Header {
    std::int32_t width = 0;
    std::int32_t height = 0;
    std::uint32_t pixel_offset = 0;
    bool top_down = false;
};

std::int64_t RowPadding(std::int64_t width) {
    return (kRowAlignment - width * kBytesPerPixel % kRowAlignment) % kRowAlignment;
}

std::int64_t RowSize(std::int64_t width) {
    return width * kBytesPerPixel + RowPadding(width);
}

bool AreValidDimensions(std::int64_t width, std::int64_t height) {
    return width > 0 && height > 0 && width <= kMaxPixelCount / height;
}

std::expected<Header, Error> ReadHeader(std::istream& input) {
    const auto signature = bytes::Read2B(input);

    if (!signature) {
        return std::unexpected(Error::kTruncated);
    }

    if (*signature != kSignature) {
        return std::unexpected(Error::kBadSignature);
    }

    const auto file_size = bytes::Read4B(input);
    const auto reserved = bytes::Read4B(input);
    const auto pixel_offset = bytes::Read4B(input);
    const auto info_size = bytes::Read4B(input);
    const auto width = bytes::Read4B(input);
    const auto height = bytes::Read4B(input);
    const auto planes = bytes::Read2B(input);
    const auto bits_per_pixel = bytes::Read2B(input);
    const auto compression = bytes::Read4B(input);
    const auto image_size = bytes::Read4B(input);
    const auto x_resolution = bytes::Read4B(input);
    const auto y_resolution = bytes::Read4B(input);
    const auto colors_used = bytes::Read4B(input);
    const auto colors_important = bytes::Read4B(input);

    if (!file_size || !reserved || !pixel_offset || !info_size || !width || !height || !planes ||
        !bits_per_pixel || !compression || !image_size || !x_resolution || !y_resolution ||
        !colors_used || !colors_important) {
        return std::unexpected(Error::kTruncated);
    }

    if (*info_size < kInfoHeaderSize || *planes != kPlanes) {
        return std::unexpected(Error::kUnsupportedHeader);
    }

    if (*bits_per_pixel != kBitsPerPixel) {
        return std::unexpected(Error::kUnsupportedBitDepth);
    }

    if (*compression != kNoCompression) {
        return std::unexpected(Error::kUnsupportedCompression);
    }

    if (*pixel_offset < std::uint64_t{kFileHeaderSize} + *info_size) {
        return std::unexpected(Error::kInvalidOffset);
    }

    const std::int64_t signed_width = static_cast<std::int32_t>(*width);
    const std::int64_t signed_height = static_cast<std::int32_t>(*height);

    const bool top_down = signed_height < 0;

    const std::int64_t absolute_height = top_down ? -signed_height : signed_height;

    if (!AreValidDimensions(signed_width, absolute_height)) {
        return std::unexpected(Error::kInvalidDimensions);
    }

    return Header{
        .width = static_cast<std::int32_t>(signed_width),
        .height = static_cast<std::int32_t>(absolute_height),
        .pixel_offset = *pixel_offset,
        .top_down = top_down,
    };
}

std::expected<void, Error> WriteHeader(std::ostream& output, std::int32_t width, std::int32_t height) {
    const auto image_size = static_cast<std::uint32_t>(RowSize(width) * height);

    const bool written =
        bytes::Write2B(output, kSignature) &&
        bytes::Write4B(output, kPixelDataOffset + image_size) &&
        bytes::Write4B(output, 0) &&
        bytes::Write4B(output, kPixelDataOffset) &&
        bytes::Write4B(output, kInfoHeaderSize) &&
        bytes::Write4B(output, static_cast<std::uint32_t>(width)) &&
        bytes::Write4B(output, static_cast<std::uint32_t>(height)) &&
        bytes::Write2B(output, kPlanes) &&
        bytes::Write2B(output, kBitsPerPixel) &&
        bytes::Write4B(output, kNoCompression) &&
        bytes::Write4B(output, image_size) &&
        bytes::Write4B(output, kPixelsPerMeter) &&
        bytes::Write4B(output, kPixelsPerMeter) &&
        bytes::Write4B(output, 0) &&
        bytes::Write4B(output, 0);

    if (!written) {
        return std::unexpected(Error::kWriteFailed);
    }

    return {};
}

std::expected<Pixel, Error> ReadPixel(std::istream& input) {
    const auto blue = bytes::Read1B(input);
    const auto green = bytes::Read1B(input);
    const auto red = bytes::Read1B(input);

    if (!blue || !green || !red) {
        return std::unexpected(Error::kTruncated);
    }

    return Pixel{.blue = *blue, .green = *green, .red = *red};
}

std::expected<void, Error> WritePixel(std::ostream& output, Pixel pixel) {
    const bool written = bytes::Write1B(output, pixel.blue) && bytes::Write1B(output, pixel.green) &&
                         bytes::Write1B(output, pixel.red);

    if (!written) {
        return std::unexpected(Error::kWriteFailed);
    }

    return {};
}

}  // namespace

Image::Image(std::int32_t width, std::int32_t height, Pixel fill)
    : width_(width),
      height_(height),
      bits_per_pixel_(kBitsPerPixel),
      pixels_(static_cast<std::size_t>(width) * static_cast<std::size_t>(height), fill) {}

std::expected<Image, Error> Image::Create(std::int32_t width, std::int32_t height, Pixel fill) {
    if (!AreValidDimensions(width, height)) {
        return std::unexpected(Error::kInvalidDimensions);
    }
    return Image(width, height, fill);
}

std::expected<Image, Error> Image::Load(const std::filesystem::path& path) {
    std::error_code code;

    if (!std::filesystem::exists(path, code)) {
        return std::unexpected(Error::kFileNotFound);
    }

    const auto file_size = std::filesystem::file_size(path, code);

    if (code) {
        return std::unexpected(Error::kOpenFailed);
    }

    std::ifstream input(path, std::ios::binary);

    if (!input.is_open()) {
        return std::unexpected(Error::kOpenFailed);
    }

    const auto header = ReadHeader(input);

    if (!header) {
        return std::unexpected(header.error());
    }

    const auto data_size = static_cast<std::uint64_t>(RowSize(header->width) * header->height);

    if (file_size < header->pixel_offset + data_size) {
        return std::unexpected(Error::kTruncated);
    }

    input.seekg(header->pixel_offset);

    Image image(header->width, header->height, Pixel{});

    const std::int64_t padding = RowPadding(header->width);

    for (std::int32_t row = 0; row < header->height; ++row) {
        const std::int32_t y = header->top_down ? row : header->height - 1 - row;

        for (std::int32_t x = 0; x < header->width; ++x) {
            const auto pixel = ReadPixel(input);

            if (!pixel) {
                return std::unexpected(pixel.error());
            }

            image.Set(x, y, *pixel);
        }

        input.ignore(padding);
    }

    return image;
}

std::expected<void, Error> Image::Save(const std::filesystem::path& path) const {
    std::ofstream output(path, std::ios::binary | std::ios::trunc);

    if (!output.is_open()) {
        return std::unexpected(Error::kOpenFailed);
    }

    if (const auto header = WriteHeader(output, width_, height_); !header) {
        return std::unexpected(header.error());
    }

    const std::int64_t padding = RowPadding(width_);

    for (std::int32_t y = height_ - 1; y >= 0; --y) {
        for (std::int32_t x = 0; x < width_; ++x) {
            if (const auto pixel = WritePixel(output, At(x, y)); !pixel) {
                return std::unexpected(pixel.error());
            }
        }

        for (std::int64_t index = 0; index < padding; ++index) {
            if (!bytes::Write1B(output, 0)) {
                return std::unexpected(Error::kWriteFailed);
            }
        }
    }

    output.close();

    if (!output) {
        return std::unexpected(Error::kWriteFailed);
    }
    
    return {};
}

std::int32_t Image::width() const {
    return width_;
}

std::int32_t Image::height() const {
    return height_;
}

std::uint16_t Image::bits_per_pixel() const {
    return bits_per_pixel_;
}

Pixel Image::At(std::int32_t x, std::int32_t y) const {
    return pixels_[IndexOf(x, y)];
}

void Image::Set(std::int32_t x, std::int32_t y, Pixel pixel) {
    pixels_[IndexOf(x, y)] = pixel;
}

std::size_t Image::IndexOf(std::int32_t x, std::int32_t y) const {
    assert(x >= 0 && x < width_ && y >= 0 && y < height_);
    return static_cast<std::size_t>(y) * static_cast<std::size_t>(width_) + static_cast<std::size_t>(x);
}

}  // namespace bmp
