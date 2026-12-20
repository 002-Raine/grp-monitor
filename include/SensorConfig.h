/**
 * @file SensorConfig.h
 * @brief Конфигурация одного датчика: тип, пороги и единицы измерения.
 */
#ifndef GRP_SENSORCONFIG_H
#define GRP_SENSORCONFIG_H

#include <string>

namespace grp {

/** @brief Тип источника данных, создаваемого фабрикой. */
enum class SensorKind {
    Analog,          ///< Непрерывный параметр с шумом
    Filter,          ///< Перепад давления на постепенно засоряющемся фильтре
    RegulatorState,  ///< Дискретное состояние регуляторов
    SafetyValve      ///< Дискретное состояние предохранительного клапана
};

/** @brief Режим контроля порогов (конкретная стратегия). */
enum class ThresholdMode {
    Range,    ///< Диапазон [min, max]
    Percent,  ///< Отклонение от уставки в процентах
    Upper,    ///< Верхняя граница
    Regulator,///< Состояния регулятора: 0 — работа, 1 — резерв, 2 — отказ
    Valve     ///< Состояние клапана: 0 — закрыт, 1 — сработал
};

/**
 * @brief Пороги, единицы измерения и режим контроля параметра.
 */
struct SensorConfig {
    std::string   name;                       ///< Имя параметра
    std::string   unit;                       ///< Единица измерения
    SensorKind    kind = SensorKind::Analog;   ///< Тип датчика
    ThresholdMode mode = ThresholdMode::Range; ///< Стратегия контроля
    double nominal = 0.0;                      ///< Уставка / центр распределения
    double minValue = 0.0;                     ///< Нижняя граница нормы
    double maxValue = 0.0;                     ///< Верхняя граница нормы
    double warnMin = 0.0;                      ///< Абсолютная нижняя граница предупреждения
    double warnMax = 0.0;                      ///< Абсолютная верхняя граница предупреждения
    double warnPct = 0.0;                      ///< Предупреждение, % от уставки
    double alarmPct = 0.0;                     ///< Авария, % от уставки
    double upperWarn = 0.0;                    ///< Предупредительная граница сверху
    double upperAlarm = 0.0;                   ///< Аварийная граница сверху
};

} // namespace grp

#endif // GRP_SENSORCONFIG_H
