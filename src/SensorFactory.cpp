/**
 * @file SensorFactory.cpp
 * @brief Реализация фабрики датчиков.
 */
#include "SensorFactory.h"
#include "FilterSensor.h"
#include "RandomSensor.h"
#include "RegulatorSensor.h"
#include "SafetyValveSensor.h"

namespace grp {

std::unique_ptr<ISensor> SensorFactory::create(const SensorConfig& cfg,
                                               unsigned seed) {
    switch (cfg.kind) {
        case SensorKind::Filter:
            return std::make_unique<FilterSensor>(cfg, seed);
        case SensorKind::RegulatorState:
            return std::make_unique<RegulatorSensor>(cfg, seed);
        case SensorKind::SafetyValve:
            return std::make_unique<SafetyValveSensor>(cfg, seed);
        case SensorKind::Analog:
        default:
            return std::make_unique<RandomSensor>(cfg, seed);
    }
}

} // namespace grp
