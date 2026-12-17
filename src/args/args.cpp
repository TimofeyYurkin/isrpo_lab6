#include "args/args.h"

#include <charconv>
#include <string_view>
#include <system_error>
#include <vector>

namespace args {

namespace {

constexpr std::size_t kPathCount = 3;

std::expected<watermark::Position, Error> ParsePosition(std::string_view text) {
    if (text == "bottom-right") {
        return watermark::Position::kBottomRight;
    }

    if (text == "center") {
        return watermark::Position::kCenter;
    }

    return std::unexpected(Error{ErrorCode::kInvalidPosition, std::string(text)});
}

std::expected<double, Error> ParseAlpha(std::string_view text) {
    double alpha = 0.0;
    const char* end = text.data() + text.size();

    const auto [pointer, code] = std::from_chars(text.data(), end, alpha);

    if (code != std::errc{} || pointer != end || !watermark::IsValidAlpha(alpha)) {
        return std::unexpected(Error{ErrorCode::kInvalidAlpha, std::string(text)});
    }

    return alpha;
}

}  // namespace

std::expected<Options, Error> Parse(int argc, const char* const* argv) {
    if (argc <= 1) {
        return std::unexpected(Error{ErrorCode::kNoArguments, {}});
    }

    Options options;
    std::vector<std::string_view> paths;

    for (int index = 1; index < argc; ++index) {
        const std::string_view argument = argv[index];

        if (argument == "-h" || argument == "--help") {
            options.show_help = true;
            return options;
        }

        if (argument == "--position" || argument == "--alpha") {
            if (index + 1 >= argc) {
                return std::unexpected(Error{ErrorCode::kMissingValue, std::string(argument)});
            }

            const std::string_view value = argv[++index];

            if (argument == "--position") {
                const auto position = ParsePosition(value);

                if (!position) {
                    return std::unexpected(position.error());
                }

                options.settings.position = *position;
            } 
            else {
                const auto alpha = ParseAlpha(value);

                if (!alpha) {
                    return std::unexpected(alpha.error());
                }

                options.settings.alpha = *alpha;
            }

            continue;
        }

        if (argument.starts_with("-")) {
            return std::unexpected(Error{ErrorCode::kUnknownOption, std::string(argument)});
        }

        paths.push_back(argument);
    }

    if (paths.size() != kPathCount) {
        return std::unexpected(Error{ErrorCode::kWrongPathCount, std::to_string(paths.size())});
    }

    options.input = paths[0];
    options.watermark = paths[1];
    options.output = paths[2];

    return options;
}

}  // namespace args
