/**
 * @file SafetyValveSensor.h
 * @brief Имитационный датчик срабатывания предохранительного клапана.
 */
#ifndef GRP_SAFETYVALVESENSOR_H
#define GRP_SAFETYVALVESENSOR_H

#include "ISensor.h"
#include "SensorConfig.h"
#include <random>

namespace grp {

/**
 * @brief Дискретный датчик предохранительного клапана.
 *
 * 0 — клапан закрыт, 1 — клапан сработал (аварийное событие).
 */
class SafetyValveSensor : public ISensor {
public:
    SafetyValveSensor(const SensorConfig& cfg, unsigned seed);

    double read() override;
    const std::string& name() const override;
    const std::string& unit() const override;

private:
    SensorConfig m_cfg;
    std::mt19937 m_rng;
};

} // namespace grp

#endif // GRP_SAFETYVALVESENSOR_H
