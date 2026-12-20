/**
 * @file test_logger.cpp
 * @brief Тесты файлового журнала и счётчиков Logger.
 */
#include <gtest/gtest.h>
#include "Logger.h"
#include <filesystem>
#include <fstream>
#include <sstream>

using namespace grp;

namespace {

std::filesystem::path tempLog(const std::string& name) {
    return std::filesystem::temp_directory_path() / name;
}

Reading makeReading() {
    Reading r;
    r.name = "Давление на входе";
    r.value = 0.45;
    r.unit = "МПа";
    r.level = Level::Normal;
    r.display = "0.450";
    return r;
}

} // namespace

TEST(Logger, WritesReadingsAndEventsToFile) {
    const auto path = tempLog("grp_logger_test.log");
    {
        Logger logger(path.string(), false, true);
        logger.onReading(makeReading());
        logger.onEvent("АВАРИЯ: тестовое событие");
        EXPECT_EQ(logger.readingCount(), 1U);
        EXPECT_EQ(logger.eventCount(), 1U);
    }

    std::ifstream in(path);
    std::stringstream buffer;
    buffer << in.rdbuf();
    const std::string content = buffer.str();
    EXPECT_NE(content.find("Давление на входе = 0.450 МПа"),
              std::string::npos);
    EXPECT_NE(content.find("АВАРИЯ: тестовое событие"), std::string::npos);

    std::error_code ec;
    std::filesystem::remove(path, ec);
}

TEST(Logger, TruncatesExistingFile) {
    const auto path = tempLog("grp_logger_truncate.log");
    {
        std::ofstream out(path);
        out << "старое содержимое\n";
    }
    {
        Logger logger(path.string(), false, true);
        logger.onReading(makeReading());
    }

    std::ifstream in(path);
    std::stringstream buffer;
    buffer << in.rdbuf();
    EXPECT_EQ(buffer.str().find("старое содержимое"), std::string::npos);

    std::error_code ec;
    std::filesystem::remove(path, ec);
}
