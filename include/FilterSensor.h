/**
 * @file FilterSensor.h
 * @brief Имитационный датчик перепада давления на фильтре.
 */
#ifndef GRP_FILTERSENSOR_H
#define GRP_FILTERSENSOR_H

#include "ISensor.h"
#include "SensorConfig.h"
#include <random>

namespace grp {

/**
 * @brief Датчик постепенного засорения фильтра.
 *
 * Перепад давления медленно растёт от цикла к циклу, что позволяет
 * заблаговременно получить предупреждение о засорении. Поверх тренда
 * накладывается небольшой нормальный шум.
 */
class FilterSensor : public ISensor {
public:
    FilterSensor(const SensorConfig& cfg, unsigned seed);

    double read() override;
    const std::string& name() const override;
    const std::string& unit() const override;

private:
    SensorConfig m_cfg;
    std::mt19937 m_rng;
    std::normal_distribution<double> m_noise;
    unsigned m_steps = 0;
};

} // namespace grp

#endif // GRP_FILTERSENSOR_H
