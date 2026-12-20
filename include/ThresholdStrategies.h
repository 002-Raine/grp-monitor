/**
 * @file ThresholdStrategies.h
 * @brief Конкретные стратегии контроля порогов.
 */
#ifndef GRP_THRESHOLDSTRATEGIES_H
#define GRP_THRESHOLDSTRATEGIES_H

#include "IThresholdStrategy.h"

namespace grp {

/** @brief Контроль по диапазону [min, max]. */
class RangeThresholdStrategy final : public IThresholdStrategy {
public:
    Level evaluate(double value, const SensorConfig& cfg,
                   std::string& note) const override;
};

/** @brief Контроль отклонения от уставки в процентах. */
class PercentThresholdStrategy final : public IThresholdStrategy {
public:
    Level evaluate(double value, const SensorConfig& cfg,
                   std::string& note) const override;
};

/** @brief Контроль по верхним границам. */
class UpperThresholdStrategy final : public IThresholdStrategy {
public:
    Level evaluate(double value, const SensorConfig& cfg,
                   std::string& note) const override;
};

/** @brief Интерпретация состояний регулятора (работа / резерв / отказ). */
class RegulatorStateStrategy final : public IThresholdStrategy {
public:
    Level evaluate(double value, const SensorConfig& cfg,
                   std::string& note) const override;
};

/** @brief Интерпретация состояния предохранительного клапана. */
class ValveStateStrategy final : public IThresholdStrategy {
public:
    Level evaluate(double value, const SensorConfig& cfg,
                   std::string& note) const override;
};

} // namespace grp

#endif // GRP_THRESHOLDSTRATEGIES_H
