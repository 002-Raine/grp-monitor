/**
 * @file RegulatorSensor.cpp
 * @brief Имитация состояний регуляторов давления.
 */
#include "RegulatorSensor.h"

namespace grp {

RegulatorSensor::RegulatorSensor(const SensorConfig& cfg, unsigned seed)
    : m_cfg(cfg), m_rng(seed) {}

double RegulatorSensor::read() {
    // 4 % — отказ регулятора; 8 % — переключение рабочей/резервной линии.
    if (m_rng() % 100 < 4) {
        return 2.0;
    }
    if (m_rng() % 100 < 8) {
        m_state = 1 - m_state;
    }
    return static_cast<double>(m_state);
}

const std::string& RegulatorSensor::name() const { return m_cfg.name; }

const std::string& RegulatorSensor::unit() const { return m_cfg.unit; }

} // namespace grp
