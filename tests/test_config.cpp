/**
 * @file test_config.cpp
 * @brief Тесты загрузчика конфигурации.
 */
#include <gtest/gtest.h>
#include "ConfigLoader.h"
#include <filesystem>
#include <fstream>
#include <stdexcept>

using namespace grp;

namespace {

std::string configPath() {
    std::filesystem::path p = std::filesystem::current_path();
    for (int i = 0; i < 4; ++i) {
        const auto candidate = p / "config" / "grp.ini";
        if (std::filesystem::exists(candidate)) return candidate.string();
        p = p.parent_path();
    }
    return "config/grp.ini";
}

} // namespace

TEST(ConfigLoader, LoadsEightSensors) {
    const auto cfg = ConfigLoader::load(configPath());
    EXPECT_EQ(cfg.size(), 8U);
}

TEST(ConfigLoader, ParsesInletAlarmAndWarningBounds) {
    const auto cfg = ConfigLoader::load(configPath());
    bool found = false;
    for (const auto& c : cfg) {
        if (c.name == "Давление на входе") {
            found = true;
            EXPECT_NEAR(c.minValue, 0.25, 1e-9);
            EXPECT_NEAR(c.maxValue, 0.65, 1e-9);
            EXPECT_NEAR(c.warnMin, 0.30, 1e-9);
            EXPECT_NEAR(c.warnMax, 0.60, 1e-9);
        }
    }
    EXPECT_TRUE(found);
}

TEST(ConfigLoader, ParsesPercentSensor) {
    const auto cfg = ConfigLoader::load(configPath());
    bool found = false;
    for (const auto& c : cfg) {
        if (c.name == "Давление на выходе") {
            found = true;
            EXPECT_EQ(c.mode, ThresholdMode::Percent);
            EXPECT_NEAR(c.nominal, 0.30, 1e-9);
            EXPECT_NEAR(c.warnPct, 10.0, 1e-9);
            EXPECT_NEAR(c.alarmPct, 20.0, 1e-9);
        }
    }
    EXPECT_TRUE(found);
}

TEST(ConfigLoader, ParsesFilterSensor) {
    const auto cfg = ConfigLoader::load(configPath());
    bool found = false;
    for (const auto& c : cfg) {
        if (c.name == "Перепад давления на фильтре") {
            found = true;
            EXPECT_EQ(c.kind, SensorKind::Filter);
            EXPECT_EQ(c.mode, ThresholdMode::Upper);
            EXPECT_NEAR(c.upperWarn, 0.040, 1e-9);
            EXPECT_NEAR(c.upperAlarm, 0.080, 1e-9);
        }
    }
    EXPECT_TRUE(found);
}

TEST(ConfigLoader, ParsesRegulatorSensor) {
    const auto cfg = ConfigLoader::load(configPath());
    bool found = false;
    for (const auto& c : cfg) {
        if (c.name == "Состояние регуляторов") {
            found = true;
            EXPECT_EQ(c.kind, SensorKind::RegulatorState);
            EXPECT_EQ(c.mode, ThresholdMode::Regulator);
        }
    }
    EXPECT_TRUE(found);
}

TEST(ConfigLoader, ParsesValveSensor) {
    const auto cfg = ConfigLoader::load(configPath());
    bool found = false;
    for (const auto& c : cfg) {
        if (c.name == "Предохранительный клапан") {
            found = true;
            EXPECT_EQ(c.kind, SensorKind::SafetyValve);
            EXPECT_EQ(c.mode, ThresholdMode::Valve);
        }
    }
    EXPECT_TRUE(found);
}

TEST(ConfigLoader, RejectsUnknownMode) {
    const auto file = std::filesystem::temp_directory_path() /
                      "grp_bad_mode.ini";
    {
        std::ofstream out(file);
        out << "[sensor]\n"
            << "name = Тест\n"
            << "unit = x\n"
            << "kind = analog\n"
            << "mode = bad_mode\n";
    }
    EXPECT_THROW(ConfigLoader::load(file.string()), std::runtime_error);
    std::error_code ec;
    std::filesystem::remove(file, ec);
}

TEST(ConfigLoader, RejectsMissingFile) {
    EXPECT_THROW(ConfigLoader::load("no_such_file_grp.ini"),
                 std::runtime_error);
}
