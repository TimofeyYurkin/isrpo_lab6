#include "output/output.h"

namespace output {

namespace {

std::string_view RoleName(FileRole role) {
    switch (role) {
        case FileRole::kInput:
            return "исходного изображения";

        case FileRole::kWatermark:
            return "водяного знака";

        case FileRole::kResult:
            return "результата";
    }

    return "неизвестного назначения";
}

std::string_view Describe(bmp::Error error) {
    switch (error) {
        case bmp::Error::kFileNotFound:
            return "файл не найден";

        case bmp::Error::kOpenFailed:
            return "не удалось открыть файл";

        case bmp::Error::kTruncated:
            return "файл повреждён или обрезан";

        case bmp::Error::kBadSignature:
            return "файл не является BMP";

        case bmp::Error::kUnsupportedHeader:
            return "неподдерживаемый заголовок BMP";

        case bmp::Error::kUnsupportedBitDepth:
            return "поддерживаются только 24-битные BMP";

        case bmp::Error::kUnsupportedCompression:
            return "сжатые BMP не поддерживаются";

        case bmp::Error::kInvalidDimensions:
            return "недопустимые размеры изображения";

        case bmp::Error::kInvalidOffset:
            return "неверное смещение до пикселей";
            
        case bmp::Error::kWriteFailed:
            return "не удалось записать файл";
    }
    return "неизвестная ошибка";
}

}  // namespace

void PrintUsage(std::ostream& stream, std::string_view program) {
    stream << "Использование:\n"
           << "  " << program << " <исходный.bmp> <знак.bmp> <результат.bmp> [параметры]\n"
           << "Параметры:\n"
           << "  --position bottom-right|center  положение знака (по умолчанию bottom-right)\n"
           << "  --alpha <число от 0 до 1>       непрозрачность знака (по умолчанию "
           << watermark::kDefaultAlpha << ")\n"
           << "  -h, --help                      показать эту справку\n";
}

void PrintArgsError(std::ostream& stream, const args::Error& error) {
    stream << "Ошибка в аргументах: ";
    switch (error.code) {
        case args::ErrorCode::kNoArguments:
            stream << "аргументы не заданы";
            break;

        case args::ErrorCode::kUnknownOption:
            stream << "неизвестный параметр " << error.detail;
            break;

        case args::ErrorCode::kMissingValue:
            stream << "не задано значение параметра " << error.detail;
            break;

        case args::ErrorCode::kInvalidPosition:
            stream << "неизвестное положение знака: " << error.detail;
            break;

        case args::ErrorCode::kInvalidAlpha:
            stream << "значение alpha должно быть числом от 0 до 1, получено: " << error.detail;
            break;

        case args::ErrorCode::kWrongPathCount:
            stream << "нужно указать ровно 3 пути, указано: " << error.detail;
            break;
    }
    stream << '\n';
}

void PrintFileError(std::ostream& stream, FileRole role, const std::filesystem::path& path, bmp::Error error) {
    stream << "Ошибка файла " << RoleName(role) << " «" << path.string() << "»: " << Describe(error) << '\n';
}

void PrintWatermarkError(std::ostream& stream, watermark::Error error) {
    switch (error) {
        case watermark::Error::kInvalidAlpha:
            stream << "Ошибка: значение alpha должно быть от 0 до 1\n";
            break;

        case watermark::Error::kWatermarkTooLarge:
            stream << "Ошибка: размеры изображений не совпадают — водяной знак больше исходного изображения\n";
            break;
    }
}

void PrintLoaded(std::ostream& stream, FileRole role, const std::filesystem::path& path, const bmp::Image& image) {
    stream << "Загружен файл " << RoleName(role) << " «" << path.string() << "»: " << image.width() << "x"
           << image.height() << '\n';
}

void PrintSuccess(std::ostream& stream, const std::filesystem::path& path) {
    stream << "Водяной знак наложен, результат сохранён в «" << path.string() << "»\n";
}

}  // namespace output
