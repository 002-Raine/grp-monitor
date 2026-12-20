/**
 * @file RandomSensor.cpp
 * @brief Имитация аналоговых измерений с эпизодическими отклонениями.
 */
#include "RandomSensor.h"
#include <algorithm>
#include <cmath>

namespace grp {

RandomSensor::RandomSensor(const SensorConfig& cfg, unsigned seed)
    : m_cfg(cfg), m_rng(seed) {
    double spread = 1.0;
    if (cfg.mode == ThresholdMode::Percent) {
        spread = std::max(0.015, 0.05 * std::fabs(cfg.nominal));
    } else if (cfg.mode == ThresholdMode::Upper) {
        spread = std::max(1e-3, cfg.upperWarn) / 6.0;
    } else if (cfg.mode == ThresholdMode::Range) {
        spread = std::max(1e-3, cfg.maxValue - cfg.minValue) / 12.0;
    }
    m_dist = std::normal_distribution<double>(cfg.nominal, spread);
}

double RandomSensor::read() {
    // 2 % — аварийное отклонение, ещё 4 % — предупредительное.
    // Остальные значения приходят из нормального распределения вокруг уставки.
    const unsigned roll = m_rng() % 100;
    if (roll < 2) return makeAlarmValue();
    if (roll < 6) return makeWarningValue();

    double v = m_dist(m_rng);
    if (m_cfg.minValue >= 0.0 && v < 0.0) v = 0.0;
    return v;
}

double RandomSensor::makeAlarmValue() {
    const bool high = (m_rng() % 2) == 0;
    switch (m_cfg.mode) {
        case ThresholdMode::Percent:
            return m_cfg.nominal * (high ? 1.30 : 0.70);
        case ThresholdMode::Upper: {
            const double step = std::max(0.1 * std::fabs(m_cfg.upperAlarm),
                                         0.1 * std::max(1.0, m_cfg.upperAlarm - m_cfg.upperWarn));
            return m_cfg.upperAlarm + step;
        }
        case ThresholdMode::Range: {
            const double span = std::max(1e-6, m_cfg.maxValue - m_cfg.minValue);
            return high ? m_cfg.maxValue + 0.15 * span
                        : m_cfg.minValue - 0.15 * span;
        }
        default:
            return m_cfg.upperAlarm + 1.0;
    }
}

double RandomSensor::makeWarningValue() {
    const bool high = (m_rng() % 2) == 0;
    if (m_cfg.mode == ThresholdMode::Percent) {
        return m_cfg.nominal * (high ? 1.15 : 0.85);
    }
    if (m_cfg.mode == ThresholdMode::Upper) {
        return 0.5 * (m_cfg.upperWarn + m_cfg.upperAlarm);
    }
    if (m_cfg.mode == ThresholdMode::Range) {
        // При наличии абсолютных границ предупреждения выходим за них,
        // но остаёмся внутри аварийного диапазона.
        if (m_cfg.warnMax > m_cfg.warnMin &&
            m_cfg.warnMax > m_cfg.minValue && m_cfg.warnMin < m_cfg.maxValue) {
            if (high) {
                return m_cfg.warnMax + 0.25 * (m_cfg.maxValue - m_cfg.warnMax);
            }
            return m_cfg.warnMin - 0.25 * (m_cfg.warnMin - m_cfg.minValue);
        }
        const double margin = std::min(m_cfg.maxValue - m_cfg.nominal,
                                       m_cfg.nominal - m_cfg.minValue);
        if (margin <= 0.0) return m_cfg.nominal;
        return m_cfg.nominal + (high ? 0.85 * margin : -0.85 * margin);
    }
    return m_cfg.nominal;
}

const std::string& RandomSensor::name() const { return m_cfg.name; }

const std::string& RandomSensor::unit() const { return m_cfg.unit; }

} // namespace grp
