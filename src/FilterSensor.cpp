/**
 * @file FilterSensor.cpp
 * @brief Имитация роста перепада давления на засоряющемся фильтре.
 */
#include "FilterSensor.h"
#include <algorithm>

namespace grp {

FilterSensor::FilterSensor(const SensorConfig& cfg, unsigned seed)
    : m_cfg(cfg), m_rng(seed), m_noise(0.0, 0.002) {}

double FilterSensor::read() {
    ++m_steps;
    // 0,0015 МПа за цикл — плавное засорение; шум ±0,002 МПа.
    const double trend = 0.0015 * static_cast<double>(m_steps);
    return std::max(0.0, m_cfg.nominal + trend + m_noise(m_rng));
}

const std::string& FilterSensor::name() const { return m_cfg.name; }

const std::string& FilterSensor::unit() const { return m_cfg.unit; }

} // namespace grp
