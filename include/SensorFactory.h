/**
 * @file SensorFactory.h
 * @brief Фабрика датчиков (паттерн Factory Method).
 */
#ifndef GRP_SENSORFACTORY_H
#define GRP_SENSORFACTORY_H

#include "ISensor.h"
#include "SensorConfig.h"
#include <memory>

namespace grp {

/**
 * @brief Создаёт конкретный датчик по конфигурации.
 *
 * Потребитель получает интерфейс ISensor и не зависит от классов
 * RandomSensor, RegulatorSensor и SafetyValveSensor.
 */
class SensorFactory {
public:
    /**
     * @brief Создать датчик.
     * @param cfg  Конфигурация датчика.
     * @param seed Начальное зерно генератора.
     * @return Умный указатель на интерфейс ISensor.
     */
    static std::unique_ptr<ISensor> create(const SensorConfig& cfg, unsigned seed);
};

} // namespace grp

#endif // GRP_SENSORFACTORY_H
