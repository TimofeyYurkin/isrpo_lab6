#include <gtest/gtest.h>

#include <sstream>

#include "output/output.h"

TEST(Output, ReportsMissingWatermarkFile) {
    std::ostringstream stream;

    output::PrintFileError(stream, output::FileRole::kWatermark, "mark.bmp", bmp::Error::kFileNotFound);

    EXPECT_EQ(stream.str(), "Ошибка файла водяного знака «mark.bmp»: файл не найден\n");
}

TEST(Output, PrintsUsage) {
    std::ostringstream stream;

    output::PrintUsage(stream, "watermark");

    EXPECT_NE(stream.str().find("--alpha"), std::string::npos);
}

TEST(Output, ReportsSizeMismatch) {
    std::ostringstream stream;

    output::PrintWatermarkError(stream, watermark::Error::kWatermarkTooLarge);

    EXPECT_NE(stream.str().find("размеры изображений не совпадают"), std::string::npos);
}
