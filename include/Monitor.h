/**
 * @file Monitor.h
 * @brief Центральный монитор: датчики, пороги, подписчики, статистика и отчёт.
 */
#ifndef GRP_MONITOR_H
#define GRP_MONITOR_H

#include "ISensor.h"
#include "IObserver.h"
#include "SensorConfig.h"
#include "ThresholdChecker.h"
#include "Statistics.h"
#include <memory>
#include <vector>

namespace grp {

/**
 * @brief Система регистрации и мониторинга параметров ГРП.
 *
 * Monitor — издатель в паттерне Observer. Он опрашивает датчики,
 * проверяет пороги, уведомляет подписчиков, накапливает статистику и
 * формирует итоговый отчёт.
 */
class Monitor {
public:
    /** @brief Добавить датчик и его конфигурацию. */
    void addSensor(std::unique_ptr<ISensor> sensor, SensorConfig cfg);

    /** @brief Подписать наблюдателя. */
    void attach(std::shared_ptr<IObserver> observer);

    /** @brief Один цикл опроса всех датчиков. */
    void pollOnce();

    /** @brief Сформировать текстовый отчёт по накопленным данным. */
    std::string buildReport(double dtHours) const;

    size_t sensorCount() const { return m_sensors.size(); }
    int cycleCount() const { return m_cycles; }
    int alarmCount() const { return m_alarms; }
    int warningCount() const { return m_warnings; }
    int lineSwitchCount() const { return m_lineSwitches; }
    int regulatorFaultCount() const { return m_regulatorFaults; }
    int safetyValveTripCount() const { return m_valveTrips; }

private:
    struct SensorEntry {
        std::unique_ptr<ISensor> sensor;
        SensorConfig config;
        ThresholdChecker checker;
        Statistics stats;
        double lastValue = 0.0;
        Level lastLevel = Level::Normal;
        int lastRegulatorState = -1;
    };

    std::vector<SensorEntry> m_sensors;
    std::vector<std::shared_ptr<IObserver>> m_observers;
    int m_cycles = 0;
    int m_alarms = 0;
    int m_warnings = 0;
    int m_lineSwitches = 0;
    int m_regulatorFaults = 0;
    int m_valveTrips = 0;

    void notifyReading(const Reading& r);
    void notifyEvent(const std::string& msg);
};

} // namespace grp

#endif // GRP_MONITOR_H
