/**
 * @file ThresholdChecker.cpp
 * @brief Выбор и применение стратегии контроля порогов.
 */
#include "ThresholdChecker.h"
#include "ThresholdStrategies.h"
#include <stdexcept>

namespace grp {

ThresholdChecker::ThresholdChecker(SensorConfig cfg) : m_cfg(std::move(cfg)) {
    switch (m_cfg.mode) {
        case ThresholdMode::Range:
            m_strategy = std::make_unique<RangeThresholdStrategy>();
            break;
        case ThresholdMode::Percent:
            m_strategy = std::make_unique<PercentThresholdStrategy>();
            break;
        case ThresholdMode::Upper:
            m_strategy = std::make_unique<UpperThresholdStrategy>();
            break;
        case ThresholdMode::Regulator:
            m_strategy = std::make_unique<RegulatorStateStrategy>();
            break;
        case ThresholdMode::Valve:
            m_strategy = std::make_unique<ValveStateStrategy>();
            break;
    }
    if (!m_strategy) {
        throw std::invalid_argument("Неизвестный режим контроля порогов");
    }
}

Level ThresholdChecker::evaluate(double value, std::string& note) const {
    return m_strategy->evaluate(value, m_cfg, note);
}

} // namespace grp
