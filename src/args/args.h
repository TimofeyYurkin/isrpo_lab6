#pragma once

#include <expected>
#include <filesystem>
#include <string>

#include "watermark/watermark.h"

namespace args {

struct Options {
    std::filesystem::path input;
    std::filesystem::path watermark;
    std::filesystem::path output;
    watermark::Settings settings;
    bool show_help = false;
};

enum class ErrorCode {
    kNoArguments,
    kUnknownOption,
    kMissingValue,
    kInvalidPosition,
    kInvalidAlpha,
    kWrongPathCount,
};

struct Error {
    ErrorCode code;
    std::string detail;
};

/**
 * Разбирает аргументы командной строки программы.
 * @param argc Количество аргументов.
 * @param argv Массив аргументов.
 * @return Настройки запуска или описание ошибки разбора.
 */
std::expected<Options, Error> Parse(int argc, const char* const* argv);

}  // namespace args
