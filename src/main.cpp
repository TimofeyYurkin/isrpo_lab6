#include <cstdlib>
#include <iostream>

#include "args/args.h"
#include "bmp/bmp.h"
#include "output/output.h"
#include "watermark/watermark.h"

namespace {

constexpr int kUsageErrorCode = 2;
constexpr const char* kProgramName = "watermark";

}  // namespace

int main(int argc, char* argv[]) {
    const auto options = args::Parse(argc, argv);

    if (!options) {
        output::PrintArgsError(std::cerr, options.error());
        output::PrintUsage(std::cerr, kProgramName);
        return kUsageErrorCode;
    }

    if (options->show_help) {
        output::PrintUsage(std::cout, kProgramName);
        return EXIT_SUCCESS;
    }

    auto base = bmp::Image::Load(options->input);

    if (!base) {
        output::PrintFileError(std::cerr, output::FileRole::kInput, options->input, base.error());
        return EXIT_FAILURE;
    }

    output::PrintLoaded(std::cout, output::FileRole::kInput, options->input, *base);

    const auto mark = bmp::Image::Load(options->watermark);

    if (!mark) {
        output::PrintFileError(std::cerr, output::FileRole::kWatermark, options->watermark, mark.error());
        return EXIT_FAILURE;
    }

    output::PrintLoaded(std::cout, output::FileRole::kWatermark, options->watermark, *mark);

    if (const auto applied = watermark::ApplyWatermark(*base, *mark, options->settings); !applied) {
        output::PrintWatermarkError(std::cerr, applied.error());
        return EXIT_FAILURE;
    }

    if (const auto saved = base->Save(options->output); !saved) {
        output::PrintFileError(std::cerr, output::FileRole::kResult, options->output, saved.error());
        return EXIT_FAILURE;
    }

    output::PrintSuccess(std::cout, options->output);
    
    return EXIT_SUCCESS;
}
