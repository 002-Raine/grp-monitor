/**
 * @file RandomSensor.h
 * @brief Имитационный аналоговый датчик с нормальным шумом.
 */
#ifndef GRP_RANDOMSENSOR_H
#define GRP_RANDOMSENSOR_H

#include "ISensor.h"
#include "SensorConfig.h"
#include <random>

namespace grp {

/**
 * @brief Датчик, выдающий значения около уставки.
 *
 * Помимо нормального шума периодически вносятся предупредительные и
 * аварийные отклонения, чтобы система могла продемонстрировать все ветви
 * контроля порогов.
 */
class RandomSensor : public ISensor {
public:
    RandomSensor(const SensorConfig& cfg, unsigned seed);

    double read() override;
    const std::string& name() const override;
    const std::string& unit() const override;

private:
    SensorConfig m_cfg;
    std::mt19937 m_rng;
    std::normal_distribution<double> m_dist;

    double makeAlarmValue();
    double makeWarningValue();
};

} // namespace grp

#endif // GRP_RANDOMSENSOR_H
