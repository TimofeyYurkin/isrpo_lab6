#pragma once

#include <filesystem>
#include <ostream>
#include <string_view>

#include "args/args.h"
#include "bmp/bmp.h"
#include "watermark/watermark.h"

namespace output {

enum class FileRole {
    kInput,
    kWatermark,
    kResult,
};

/** @brief Печатает синтаксис запуска. @param stream Поток вывода. @param program Имя программы. */
void PrintUsage(std::ostream& stream, std::string_view program);
/** @brief Печатает ошибку разбора параметров. @param stream Поток вывода. @param error Ошибка. */
void PrintArgsError(std::ostream& stream, const args::Error& error);
/** @brief Печатает ошибку работы с файлом. @param stream Поток. @param role Назначение файла. @param path Путь. @param error Ошибка BMP. */
void PrintFileError(std::ostream& stream, FileRole role, const std::filesystem::path& path, bmp::Error error);
/** @brief Печатает ошибку наложения знака. @param stream Поток. @param error Ошибка. */
void PrintWatermarkError(std::ostream& stream, watermark::Error error);
/** @brief Печатает сведения о загруженном изображении. @param stream Поток. @param role Назначение. @param path Путь. @param image Изображение. */
void PrintLoaded(std::ostream& stream, FileRole role, const std::filesystem::path& path, const bmp::Image& image);
/** @brief Печатает сообщение об успешном сохранении. @param stream Поток. @param path Путь результата. */
void PrintSuccess(std::ostream& stream, const std::filesystem::path& path);

}  // namespace output
