/**
 * @file ThresholdChecker.h
 * @brief Контекст стратегии контроля порогов.
 *
 * Класс выбирает конкретную стратегию по режиму из конфигурации и
 * делегирует ей оценку значения. Это позволяет расширять правила контроля,
 * не изменяя монитор и датчики.
 */
#ifndef GRP_THRESHOLDCHECKER_H
#define GRP_THRESHOLDCHECKER_H

#include "IThresholdStrategy.h"
#include "SensorConfig.h"
#include "Reading.h"
#include <memory>

namespace grp {

/** @brief Контроллер порогов, использующий выбранную стратегию. */
class ThresholdChecker {
public:
    /**
     * @brief Создать контроллер по конфигурации.
     * @throw std::invalid_argument Если режим не поддерживается.
     */
    explicit ThresholdChecker(SensorConfig cfg);

    ThresholdChecker(const ThresholdChecker&) = delete;
    ThresholdChecker& operator=(const ThresholdChecker&) = delete;
    ThresholdChecker(ThresholdChecker&&) noexcept = default;
    ThresholdChecker& operator=(ThresholdChecker&&) noexcept = default;

    /**
     * @brief Проверить значение выбранной стратегией.
     * @param value Измеренное значение.
     * @param note  Пояснение причины уровня.
     */
    Level evaluate(double value, std::string& note) const;

    /** @brief Режим контроля. */
    ThresholdMode mode() const { return m_cfg.mode; }

private:
    SensorConfig m_cfg;
    std::unique_ptr<IThresholdStrategy> m_strategy;
};

} // namespace grp

#endif // GRP_THRESHOLDCHECKER_H
