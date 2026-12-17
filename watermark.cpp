#include "watermark/watermark.h"

#include <algorithm>
#include <cmath>
#include <cstdint>

namespace watermark {

namespace {

std::uint8_t BlendChannel(std::uint8_t original, std::uint8_t mark, double alpha) {
    const double mixed = original * (1.0 - alpha) + mark * alpha;
    return static_cast<std::uint8_t>(std::clamp(std::lround(mixed), 0L, 255L));
}

}  // namespace

bool IsValidAlpha(double alpha) {
    return alpha >= 0.0 && alpha <= 1.0;
}

bmp::Pixel BlendPixel(bmp::Pixel original, bmp::Pixel mark, double alpha) {
    return bmp::Pixel{
        .blue = BlendChannel(original.blue, mark.blue, alpha),
        .green = BlendChannel(original.green, mark.green, alpha),
        .red = BlendChannel(original.red, mark.red, alpha),
    };
}

std::expected<void, Error> ApplyWatermark(bmp::Image& base, const bmp::Image& mark, const Settings& settings) {
    if (!IsValidAlpha(settings.alpha)) {
        return std::unexpected(Error::kInvalidAlpha);
    }
    if (mark.width() > base.width() || mark.height() > base.height()) {
        return std::unexpected(Error::kWatermarkTooLarge);
    }

    std::int32_t left = base.width() - mark.width();
    std::int32_t top = base.height() - mark.height();
    if (settings.position == Position::kCenter) {
        left /= 2;
        top /= 2;
    }

    for (std::int32_t y = 0; y < mark.height(); ++y) {
        for (std::int32_t x = 0; x < mark.width(); ++x) {
            const bmp::Pixel blended = BlendPixel(base.At(left + x, top + y), mark.At(x, y), settings.alpha);
            base.Set(left + x, top + y, blended);
        }
    }
    return {};
}

}  // namespace watermark
