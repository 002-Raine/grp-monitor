/**
 * @file RegulatorSensor.h
 * @brief Имитационный датчик состояния регуляторов давления.
 */
#ifndef GRP_REGULATORSENSOR_H
#define GRP_REGULATORSENSOR_H

#include "ISensor.h"
#include "SensorConfig.h"
#include <random>

namespace grp {

/**
 * @brief Дискретный датчик состояния регуляторов.
 *
 * Коды: 0 — рабочая линия, 1 — резервная линия, 2 — отказ регулятора.
 * Периодически имитируется переключение рабочей/резервной линии и отказ.
 */
class RegulatorSensor : public ISensor {
public:
    RegulatorSensor(const SensorConfig& cfg, unsigned seed);

    double read() override;
    const std::string& name() const override;
    const std::string& unit() const override;

private:
    SensorConfig m_cfg;
    std::mt19937 m_rng;
    int m_state = 0;
};

} // namespace grp

#endif // GRP_REGULATORSENSOR_H
