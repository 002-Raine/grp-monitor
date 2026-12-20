/**
 * @file ThresholdStrategy.cpp
 * @brief Реализации стратегий контроля порогов.
 */
#include "ThresholdStrategies.h"
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>

namespace grp {

namespace {

std::string formatNumber(double v) {
    std::ostringstream os;
    os << std::fixed << std::setprecision(3) << v;
    return os.str();
}

} // namespace

Level RangeThresholdStrategy::evaluate(double value,
                                       const SensorConfig& cfg,
                                       std::string& note) const {
    note.clear();

    if (value < cfg.minValue || value > cfg.maxValue) {
        note = "выход за диапазон [" + formatNumber(cfg.minValue) + ", " +
               formatNumber(cfg.maxValue) + "]";
        return Level::Alarm;
    }

    // Если заданы абсолютные границы предупреждения, используем их:
    // для давления на входе это 0.30/0.60 МПа при аварийном диапазоне 0.25/0.65.
    if (cfg.warnMax > cfg.warnMin &&
        cfg.warnMax > cfg.minValue && cfg.warnMin < cfg.maxValue) {
        if (value < cfg.warnMin || value > cfg.warnMax) {
            note = "выход за предупредительный диапазон [" +
                   formatNumber(cfg.warnMin) + ", " +
                   formatNumber(cfg.warnMax) + "]";
            return Level::Warning;
        }
        return Level::Normal;
    }

    const double margin = std::min(cfg.maxValue - cfg.nominal,
                                   cfg.nominal - cfg.minValue);
    if (margin > 0.0 &&
        std::fabs(value - cfg.nominal) >= 0.8 * margin) {
        note = "близко к границе диапазона";
        return Level::Warning;
    }
    return Level::Normal;
}

Level PercentThresholdStrategy::evaluate(double value,
                                         const SensorConfig& cfg,
                                         std::string& note) const {
    note.clear();
    const double denom = std::fabs(cfg.nominal) > 1e-9
                             ? std::fabs(cfg.nominal)
                             : 1.0;
    const double deviation =
        100.0 * std::fabs(value - cfg.nominal) / denom;

    if (deviation >= cfg.alarmPct) {
        std::ostringstream os;
        os << "отклонение " << std::fixed << std::setprecision(1)
           << deviation << "% >= " << cfg.alarmPct
           << "% (аварийная граница)";
        note = os.str();
        return Level::Alarm;
    }
    if (deviation >= cfg.warnPct) {
        std::ostringstream os;
        os << "отклонение " << std::fixed << std::setprecision(1)
           << deviation << "% >= " << cfg.warnPct
           << "% (предупредительная граница)";
        note = os.str();
        return Level::Warning;
    }
    return Level::Normal;
}

Level UpperThresholdStrategy::evaluate(double value,
                                       const SensorConfig& cfg,
                                       std::string& note) const {
    note.clear();
    if (value >= cfg.upperAlarm) {
        note = "превышена аварийная граница сверху";
        return Level::Alarm;
    }
    if (value >= cfg.upperWarn) {
        note = "превышена предупредительная граница сверху";
        return Level::Warning;
    }
    return Level::Normal;
}

Level RegulatorStateStrategy::evaluate(double value,
                                       const SensorConfig&,
                                       std::string& note) const {
    note.clear();
    const int state = static_cast<int>(std::lround(value));
    switch (state) {
        case 0:
            note = "рабочая линия";
            return Level::Normal;
        case 1:
            note = "резервная линия";
            return Level::Normal;
        case 2:
            note = "отказ регулятора";
            return Level::Alarm;
        default:
            note = "недостоверное состояние регулятора";
            return Level::Alarm;
    }
}

Level ValveStateStrategy::evaluate(double value,
                                   const SensorConfig&,
                                   std::string& note) const {
    note.clear();
    if (value >= 1.0) {
        note = "предохранительный клапан сработал";
        return Level::Alarm;
    }
    note = "предохранительный клапан закрыт";
    return Level::Normal;
}

} // namespace grp
