/**
 * @file test_monitor.cpp
 * @brief Тесты монитора: Observer, счётчики, журнал и отчёт.
 */
#include <gtest/gtest.h>
#include "Monitor.h"
#include <memory>
#include <string>
#include <vector>

using namespace grp;

namespace {

class SequenceSensor : public ISensor {
public:
    SequenceSensor(std::string name, std::string unit,
                   std::vector<double> values)
        : m_name(std::move(name)),
          m_unit(std::move(unit)),
          m_values(std::move(values)) {}

    double read() override {
        if (m_pos < m_values.size()) return m_values[m_pos++];
        return m_values.empty() ? 0.0 : m_values.back();
    }
    const std::string& name() const override { return m_name; }
    const std::string& unit() const override { return m_unit; }

private:
    std::string m_name;
    std::string m_unit;
    std::vector<double> m_values;
    size_t m_pos = 0;
};

class RecordingObserver : public IObserver {
public:
    void onReading(const Reading& r) override { readings.push_back(r); }
    void onEvent(const std::string& message) override {
        events.push_back(message);
    }

    std::vector<Reading> readings;
    std::vector<std::string> events;
};

SensorConfig flowConfig() {
    SensorConfig c;
    c.name = "Расход газа";
    c.unit = "м³/ч";
    c.kind = SensorKind::Analog;
    c.mode = ThresholdMode::Range;
    c.nominal = 120.0;
    c.minValue = 40.0;
    c.maxValue = 220.0;
    return c;
}

SensorConfig regulatorConfig() {
    SensorConfig c;
    c.name = "Состояние регуляторов";
    c.kind = SensorKind::RegulatorState;
    c.mode = ThresholdMode::Regulator;
    return c;
}

SensorConfig valveConfig() {
    SensorConfig c;
    c.name = "Предохранительный клапан";
    c.kind = SensorKind::SafetyValve;
    c.mode = ThresholdMode::Valve;
    return c;
}

} // namespace

TEST(Monitor, CalculatesTotalGasAndNotifiesObserver) {
    Monitor monitor;
    auto observer = std::make_shared<RecordingObserver>();
    monitor.attach(observer);

    monitor.addSensor(std::make_unique<SequenceSensor>(
                          "Расход газа", "м³/ч", std::vector<double>{60, 120, 180}),
                      flowConfig());
    monitor.pollOnce();
    monitor.pollOnce();
    monitor.pollOnce();

    EXPECT_EQ(monitor.cycleCount(), 3);
    EXPECT_EQ(observer->readings.size(), 3U);
    const std::string report = monitor.buildReport(1.0 / 60.0);
    EXPECT_NE(report.find("6.000 м³"), std::string::npos);
    EXPECT_NE(report.find("Расход газа (м³/ч)"), std::string::npos);
}

TEST(Monitor, CountsLineSwitchesAndRegulatorFaults) {
    Monitor monitor;
    monitor.addSensor(
        std::make_unique<SequenceSensor>(
            "Состояние регуляторов", "",
            std::vector<double>{0, 1, 0, 1, 2, 0}),
        regulatorConfig());
    for (int i = 0; i < 6; ++i) monitor.pollOnce();

    EXPECT_EQ(monitor.lineSwitchCount(), 4);
    EXPECT_EQ(monitor.regulatorFaultCount(), 1);
    EXPECT_EQ(monitor.alarmCount(), 1);
    const std::string report = monitor.buildReport(1.0 / 60.0);
    EXPECT_NE(report.find("переключений линий — 4"), std::string::npos);
    EXPECT_NE(report.find("отказов регулятора — 1"), std::string::npos);
}

TEST(Monitor, CountsSafetyValveTripsAndPublishesEvents) {
    Monitor monitor;
    auto observer = std::make_shared<RecordingObserver>();
    monitor.attach(observer);
    monitor.addSensor(
        std::make_unique<SequenceSensor>(
            "Предохранительный клапан", "",
            std::vector<double>{0, 1, 0}),
        valveConfig());
    monitor.pollOnce();
    monitor.pollOnce();
    monitor.pollOnce();

    EXPECT_EQ(monitor.safetyValveTripCount(), 1);
    EXPECT_EQ(monitor.alarmCount(), 1);
    ASSERT_EQ(observer->events.size(), 2U);
    EXPECT_NE(observer->events[0].find("клапан"), std::string::npos);
    EXPECT_NE(observer->events[1].find("ВОССТАНОВЛЕНИЕ"), std::string::npos);
}
