/**
 * @file test_threshold.cpp
 * @brief Тесты стратегий контроля порогов.
 */
#include <gtest/gtest.h>
#include "ThresholdChecker.h"
#include <stdexcept>
#include <string>

using namespace grp;

namespace {

SensorConfig rangeConfig() {
    SensorConfig c;
    c.name = "Давление на входе";
    c.unit = "МПа";
    c.mode = ThresholdMode::Range;
    c.nominal = 0.45;
    c.minValue = 0.30;
    c.maxValue = 0.60;
    return c;
}

SensorConfig inletConfig() {
    SensorConfig c;
    c.name = "Давление на входе";
    c.unit = "МПа";
    c.mode = ThresholdMode::Range;
    c.nominal = 0.45;
    c.minValue = 0.25;
    c.maxValue = 0.65;
    c.warnMin = 0.30;
    c.warnMax = 0.60;
    return c;
}

SensorConfig percentConfig() {
    SensorConfig c;
    c.name = "Давление на выходе";
    c.unit = "МПа";
    c.mode = ThresholdMode::Percent;
    c.nominal = 0.30;
    c.warnPct = 10.0;
    c.alarmPct = 20.0;
    return c;
}

SensorConfig upperConfig() {
    SensorConfig c;
    c.name = "Загазованность";
    c.unit = "% НКПР";
    c.mode = ThresholdMode::Upper;
    c.nominal = 5.0;
    c.upperWarn = 10.0;
    c.upperAlarm = 20.0;
    return c;
}

} // namespace

TEST(ThresholdStrategy, RangeNormal) {
    ThresholdChecker checker(rangeConfig());
    std::string note;
    EXPECT_EQ(checker.evaluate(0.45, note), Level::Normal);
    EXPECT_TRUE(note.empty());
}

TEST(ThresholdStrategy, RangeWarning) {
    ThresholdChecker checker(rangeConfig());
    std::string note;
    EXPECT_EQ(checker.evaluate(0.58, note), Level::Warning);
    EXPECT_NE(note.find("границ"), std::string::npos);
}

TEST(ThresholdStrategy, RangeAlarmLow) {
    ThresholdChecker checker(rangeConfig());
    std::string note;
    EXPECT_EQ(checker.evaluate(0.20, note), Level::Alarm);
    EXPECT_NE(note.find("диапазон"), std::string::npos);
}

TEST(ThresholdStrategy, RangeWarningBelowWarnMin) {
    ThresholdChecker checker(inletConfig());
    std::string note;
    EXPECT_EQ(checker.evaluate(0.28, note), Level::Warning);
    EXPECT_NE(note.find("предупредительный диапазон"), std::string::npos);
}

TEST(ThresholdStrategy, RangeWarningAboveWarnMax) {
    ThresholdChecker checker(inletConfig());
    std::string note;
    EXPECT_EQ(checker.evaluate(0.62, note), Level::Warning);
}

TEST(ThresholdStrategy, RangeAlarmBelowAlarmMin) {
    ThresholdChecker checker(inletConfig());
    std::string note;
    EXPECT_EQ(checker.evaluate(0.22, note), Level::Alarm);
    EXPECT_NE(note.find("0.250"), std::string::npos);
}

TEST(ThresholdStrategy, PercentNormal) {
    ThresholdChecker checker(percentConfig());
    std::string note;
    EXPECT_EQ(checker.evaluate(0.31, note), Level::Normal);
}

TEST(ThresholdStrategy, PercentWarning) {
    ThresholdChecker checker(percentConfig());
    std::string note;
    EXPECT_EQ(checker.evaluate(0.336, note), Level::Warning);
    EXPECT_NE(note.find("10"), std::string::npos);
}

TEST(ThresholdStrategy, PercentAlarm) {
    ThresholdChecker checker(percentConfig());
    std::string note;
    EXPECT_EQ(checker.evaluate(0.39, note), Level::Alarm);
    EXPECT_NE(note.find("%"), std::string::npos);
}

TEST(ThresholdStrategy, UpperWarning) {
    ThresholdChecker checker(upperConfig());
    std::string note;
    EXPECT_EQ(checker.evaluate(12.0, note), Level::Warning);
}

TEST(ThresholdStrategy, UpperAlarm) {
    ThresholdChecker checker(upperConfig());
    std::string note;
    EXPECT_EQ(checker.evaluate(21.5, note), Level::Alarm);
}

TEST(ThresholdStrategy, RegulatorWorkingIsNormal) {
    SensorConfig c;
    c.kind = SensorKind::RegulatorState;
    c.mode = ThresholdMode::Regulator;
    ThresholdChecker checker(c);
    std::string note;
    EXPECT_EQ(checker.evaluate(0.0, note), Level::Normal);
    EXPECT_EQ(note, "рабочая линия");
}

TEST(ThresholdStrategy, RegulatorReserveIsNormal) {
    SensorConfig c;
    c.kind = SensorKind::RegulatorState;
    c.mode = ThresholdMode::Regulator;
    ThresholdChecker checker(c);
    std::string note;
    EXPECT_EQ(checker.evaluate(1.0, note), Level::Normal);
    EXPECT_EQ(note, "резервная линия");
}

TEST(ThresholdStrategy, RegulatorFaultIsAlarm) {
    SensorConfig c;
    c.kind = SensorKind::RegulatorState;
    c.mode = ThresholdMode::Regulator;
    ThresholdChecker checker(c);
    std::string note;
    EXPECT_EQ(checker.evaluate(2.0, note), Level::Alarm);
    EXPECT_EQ(note, "отказ регулятора");
}

TEST(ThresholdStrategy, SafetyValveTripIsAlarm) {
    SensorConfig c;
    c.kind = SensorKind::SafetyValve;
    c.mode = ThresholdMode::Valve;
    ThresholdChecker checker(c);
    std::string note;
    EXPECT_EQ(checker.evaluate(1.0, note), Level::Alarm);
    EXPECT_NE(note.find("клапан"), std::string::npos);
}

TEST(ThresholdStrategy, SafetyValveClosedIsNormal) {
    SensorConfig c;
    c.kind = SensorKind::SafetyValve;
    c.mode = ThresholdMode::Valve;
    ThresholdChecker checker(c);
    std::string note;
    EXPECT_EQ(checker.evaluate(0.0, note), Level::Normal);
}

TEST(ThresholdStrategy, RejectsUnknownMode) {
    SensorConfig c;
    c.mode = static_cast<ThresholdMode>(99);
    EXPECT_THROW(ThresholdChecker checker(c), std::invalid_argument);
}
