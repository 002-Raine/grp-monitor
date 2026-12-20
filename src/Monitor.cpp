/**
 * @file Monitor.cpp
 * @brief Реализация центрального монитора ГРП.
 */
#include "Monitor.h"
#include <cmath>
#include <iomanip>
#include <sstream>

namespace grp {

namespace {

std::string formatNumber(double value) {
    std::ostringstream os;
    os << std::fixed << std::setprecision(3) << value;
    return os.str();
}

std::string formatValue(const SensorConfig& cfg, double value) {
    if (cfg.kind == SensorKind::RegulatorState) {
        const int state = static_cast<int>(std::lround(value));
        switch (state) {
            case 0: return "рабочая линия";
            case 1: return "резервная линия";
            case 2: return "отказ регулятора";
            default: return "недостоверное состояние";
        }
    }
    if (cfg.kind == SensorKind::SafetyValve) {
        return value >= 1.0 ? "сработал" : "закрыт";
    }
    return formatNumber(value);
}

} // namespace

void Monitor::addSensor(std::unique_ptr<ISensor> sensor, SensorConfig cfg) {
    m_sensors.push_back(SensorEntry{
        std::move(sensor), cfg, ThresholdChecker(cfg), Statistics(),
        0.0, Level::Normal, -1});
}

void Monitor::attach(std::shared_ptr<IObserver> observer) {
    if (observer) {
        m_observers.push_back(std::move(observer));
    }
}

void Monitor::notifyReading(const Reading& r) {
    for (auto& observer : m_observers) {
        observer->onReading(r);
    }
}

void Monitor::notifyEvent(const std::string& message) {
    for (auto& observer : m_observers) {
        observer->onEvent(message);
    }
}

void Monitor::pollOnce() {
    ++m_cycles;

    for (auto& entry : m_sensors) {
        const double value = entry.sensor->read();
        std::string note;
        const Level level = entry.checker.evaluate(value, note);
        const Level previousLevel = entry.lastLevel;
        entry.stats.add(value);
        entry.lastValue = value;
        entry.lastLevel = level;

        Reading reading;
        reading.name = entry.sensor->name();
        reading.value = value;
        reading.unit = entry.config.kind == SensorKind::Analog
                           ? entry.sensor->unit()
                           : std::string();
        reading.level = level;
        reading.note = note;
        reading.display = formatValue(entry.config, value);
        notifyReading(reading);

        if (entry.config.kind == SensorKind::RegulatorState) {
            const int state = static_cast<int>(std::lround(value));
            if (state == 2) {
                ++m_regulatorFaults;
            }
            if (state == 0 || state == 1) {
                if (entry.lastRegulatorState >= 0 &&
                    entry.lastRegulatorState != state) {
                    ++m_lineSwitches;
                }
                entry.lastRegulatorState = state;
            }
        }
        if (entry.config.kind == SensorKind::SafetyValve && value >= 1.0) {
            ++m_valveTrips;
        }

        // События формируются на изменениях состояния, чтобы оператор не получал
        // поток одинаковых сообщений на каждом цикле опроса.
        if (level == Level::Alarm && previousLevel != Level::Alarm) {
            ++m_alarms;
            notifyEvent("АВАРИЯ: " + reading.name + " — " + note);
        } else if (level == Level::Warning && previousLevel != Level::Warning) {
            ++m_warnings;
            notifyEvent("ПРЕДУПРЕЖДЕНИЕ: " + reading.name + " — " + note);
        } else if (level == Level::Normal && previousLevel != Level::Normal) {
            notifyEvent("ВОССТАНОВЛЕНИЕ: " + reading.name +
                        " — параметр вернулся в норму");
        }
    }
}

std::string Monitor::buildReport(double dtHours) const {
    double totalGas = 0.0;
    for (const auto& entry : m_sensors) {
        if (entry.config.kind == SensorKind::Analog &&
            entry.sensor->name().find("Расход") != std::string::npos) {
            totalGas += entry.stats.integral(dtHours);
        }
    }

    std::ostringstream os;
    os << std::fixed << std::setprecision(3);
    os << "================ ОТЧЁТ ПО ГРП ================\n";
    os << "Датчиков: " << m_sensors.size()
       << " | циклов опроса: " << m_cycles << '\n';
    os << "События ГРП: предупреждений — " << m_warnings
       << ", аварий — " << m_alarms << '\n';
    os << "  отказов регулятора — " << m_regulatorFaults
       << ", срабатываний предохранительного клапана — "
       << m_valveTrips << '\n';
    os << "Газоснабжение: суммарный расход — " << totalGas
       << " м³, переключений линий — " << m_lineSwitches << '\n';
    os << "------------------------------------------------\n";

    for (const auto& entry : m_sensors) {
        const std::string& name = entry.sensor->name();
        if (entry.config.kind == SensorKind::RegulatorState) {
            os << "Состояние регуляторов: последнее — "
               << formatValue(entry.config, entry.lastValue) << '\n';
        } else if (entry.config.kind == SensorKind::SafetyValve) {
            os << "Предохранительный клапан: последнее — "
               << formatValue(entry.config, entry.lastValue)
               << ", срабатываний — " << m_valveTrips << '\n';
        } else {
            os << name << " (" << entry.sensor->unit() << "): среднее — "
               << entry.stats.average() << ", минимум — "
               << entry.stats.minimum() << ", максимум — "
               << entry.stats.maximum() << '\n';
        }
    }
    os << "==============================================\n";
    return os.str();
}

} // namespace grp
