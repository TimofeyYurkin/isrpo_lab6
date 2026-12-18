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
    /** @brief Создаёт изображение указанного размера. @return Изображение или ошибку размеров. */
    static std::expected<Image, Error> Create(std::int32_t width, std::int32_t height, Pixel fill = {});
    /** @brief Загружает 24-битное несжатое BMP. @param path Путь к файлу. @return Изображение или ошибку загрузки. */
    static std::expected<Image, Error> Load(const std::filesystem::path& path);

    /** @brief Сохраняет изображение в BMP. @param path Путь результата. @return Ошибку записи или успех. */
    std::expected<void, Error> Save(const std::filesystem::path& path) const;

    /** @return Ширину изображения в пикселях. */
    std::int32_t width() const;
    /** @return Высоту изображения в пикселях. */
    std::int32_t height() const;
    /** @return Глубину цвета в битах на пиксель. */
    std::uint16_t bits_per_pixel() const;

    /** @brief Возвращает пиксель по координатам. @pre Координаты находятся в границах изображения. */
    Pixel At(std::int32_t x, std::int32_t y) const;
    /** @brief Заменяет пиксель. @pre Координаты находятся в границах изображения. */
    void Set(std::int32_t x, std::int32_t y, Pixel pixel);

private:
    /** Создаёт заполненный внутренний буфер изображения. */
    Image(std::int32_t width, std::int32_t height, Pixel fill);

    /** @return Индекс пикселя в линейном буфере. */
    std::size_t IndexOf(std::int32_t x, std::int32_t y) const;

    std::int32_t width_;
    std::int32_t height_;
    std::uint16_t bits_per_pixel_;
    std::vector<Pixel> pixels_;
};

}  // namespace bmp
