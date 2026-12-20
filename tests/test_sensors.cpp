/**
 * @file test_sensors.cpp
 * @brief Тесты фабрики и имитационных датчиков.
 */
#include <gtest/gtest.h>
#include "FilterSensor.h"
#include "RandomSensor.h"
#include "RegulatorSensor.h"
#include "SafetyValveSensor.h"
#include "SensorFactory.h"
#include <cmath>

using namespace grp;

namespace {

SensorConfig analogConfig() {
    SensorConfig c;
    c.name = "Давление на входе";
    c.unit = "МПа";
    c.kind = SensorKind::Analog;
    c.mode = ThresholdMode::Range;
    c.nominal = 0.45;
    c.minValue = 0.30;
    c.maxValue = 0.60;
    return c;
}

} // namespace

TEST(SensorFactory, CreatesConcreteTypes) {
    auto analog = SensorFactory::create(analogConfig(), 1);
    EXPECT_NE(dynamic_cast<RandomSensor*>(analog.get()), nullptr);

    SensorConfig filter;
    filter.kind = SensorKind::Filter;
    filter.mode = ThresholdMode::Upper;
    auto flt = SensorFactory::create(filter, 4);
    EXPECT_NE(dynamic_cast<FilterSensor*>(flt.get()), nullptr);

    SensorConfig regulator;
    regulator.kind = SensorKind::RegulatorState;
    regulator.mode = ThresholdMode::Regulator;
    auto reg = SensorFactory::create(regulator, 2);
    EXPECT_NE(dynamic_cast<RegulatorSensor*>(reg.get()), nullptr);

    SensorConfig valve;
    valve.kind = SensorKind::SafetyValve;
    valve.mode = ThresholdMode::Valve;
    auto val = SensorFactory::create(valve, 3);
    EXPECT_NE(dynamic_cast<SafetyValveSensor*>(val.get()), nullptr);
}

TEST(RandomSensor, PressureNeverNegative) {
    RandomSensor sensor(analogConfig(), 42);
    for (int i = 0; i < 300; ++i) {
        const double v = sensor.read();
        EXPECT_GE(v, 0.0);
        EXPECT_TRUE(std::isfinite(v));
    }
}

TEST(RegulatorSensor, ReturnsValidStates) {
    SensorConfig c;
    c.kind = SensorKind::RegulatorState;
    c.mode = ThresholdMode::Regulator;
    RegulatorSensor sensor(c, 7);
    for (int i = 0; i < 200; ++i) {
        const double v = sensor.read();
        EXPECT_TRUE(v == 0.0 || v == 1.0 || v == 2.0);
    }
}

TEST(SafetyValveSensor, ReturnsBinaryState) {
    SensorConfig c;
    c.kind = SensorKind::SafetyValve;
    c.mode = ThresholdMode::Valve;
    SafetyValveSensor sensor(c, 9);
    for (int i = 0; i < 200; ++i) {
        const double v = sensor.read();
        EXPECT_TRUE(v == 0.0 || v == 1.0);
    }
}
