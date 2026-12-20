/**
 * @file SafetyValveSensor.cpp
 * @brief Имитация срабатывания предохранительного клапана.
 */
#include "SafetyValveSensor.h"

namespace grp {

SafetyValveSensor::SafetyValveSensor(const SensorConfig& cfg, unsigned seed)
    : m_cfg(cfg), m_rng(seed) {}

double SafetyValveSensor::read() {
    // 7 % — срабатывание клапана; в остальных случаях клапан закрыт.
    return (m_rng() % 100 < 7) ? 1.0 : 0.0;
}

const std::string& SafetyValveSensor::name() const { return m_cfg.name; }

const std::string& SafetyValveSensor::unit() const { return m_cfg.unit; }

} // namespace grp
