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

void PrintUsage(std::ostream& stream, std::string_view program);
void PrintArgsError(std::ostream& stream, const args::Error& error);
void PrintFileError(std::ostream& stream, FileRole role, const std::filesystem::path& path, bmp::Error error);
void PrintWatermarkError(std::ostream& stream, watermark::Error error);
void PrintLoaded(std::ostream& stream, FileRole role, const std::filesystem::path& path, const bmp::Image& image);
void PrintSuccess(std::ostream& stream, const std::filesystem::path& path);

}  // namespace output
