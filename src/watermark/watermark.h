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

/** @brief Проверяет диапазон прозрачности. @return `true`, если alpha находится в [0, 1]. */
bool IsValidAlpha(double alpha);

/** @brief Смешивает цвета исходного пикселя и знака. @return Новый пиксель. */
bmp::Pixel BlendPixel(bmp::Pixel original, bmp::Pixel mark, double alpha);

/**
 * Накладывает знак на изображение справа внизу или по центру.
 * @param base Изображение, которое будет изменено.
 * @param mark Изображение водяного знака.
 * @param settings Положение и прозрачность знака.
 * @return Ошибку некорректной прозрачности или размера либо успех.
 */
std::expected<void, Error> ApplyWatermark(bmp::Image& base, const bmp::Image& mark, const Settings& settings = {});

}  // namespace watermark
