/**
 * @file IThresholdStrategy.h
 * @brief Интерфейс стратегии контроля порогов (паттерн Strategy).
 */
#ifndef GRP_ITHESHOLDSTRATEGY_H
#define GRP_ITHESHOLDSTRATEGY_H

#include "Reading.h"
#include "SensorConfig.h"
#include <string>

namespace grp {

/**
 * @brief Абстрактная стратегия оценки значения относительно порогов.
 */
class IThresholdStrategy {
public:
    virtual ~IThresholdStrategy() = default;

    /**
     * @brief Оценить значение по правилам конкретной стратегии.
     * @param value Измеренное значение.
     * @param cfg   Конфигурация датчика с порогами.
     * @param note  Пояснение причины уровня.
     * @return Normal, Warning или Alarm.
     */
    virtual Level evaluate(double value,
                           const SensorConfig& cfg,
                           std::string& note) const = 0;
};

} // namespace grp

#endif // GRP_ITHESHOLDSTRATEGY_H
