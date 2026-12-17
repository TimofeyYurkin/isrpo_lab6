#pragma once

#include <expected>

#include "bmp/bmp.h"

namespace watermark {

inline constexpr double kDefaultAlpha = 0.3;

enum class Position {
    kBottomRight,
    kCenter,
};

enum class Error {
    kInvalidAlpha,
    kWatermarkTooLarge,
};

struct Settings {
    Position position = Position::kBottomRight;
    double alpha = kDefaultAlpha;
};

bool IsValidAlpha(double alpha);

bmp::Pixel BlendPixel(bmp::Pixel original, bmp::Pixel mark, double alpha);

std::expected<void, Error> ApplyWatermark(bmp::Image& base, const bmp::Image& mark, const Settings& settings = {});

}  // namespace watermark
