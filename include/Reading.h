/**
 * @file Reading.h
 * @brief Один замер параметра технологического объекта.
 */
#ifndef GRP_READING_H
#define GRP_READING_H

#include <string>

namespace grp {

/** @brief Уровень состояния контролируемого параметра. */
enum class Level {
    Normal,   ///< Норма
    Warning,  ///< Предупреждение
    Alarm     ///< Авария
};

/**
 * @brief Результат одного опроса датчика.
 *
 * Поле display содержит человекочитаемое представление значения
 * (например, «резервная линия» для дискретного датчика регулятора).
 */
struct Reading {
    std::string name;      ///< Имя параметра
    double      value = 0.0; ///< Числовое значение
    std::string unit;      ///< Единица измерения
    Level       level = Level::Normal; ///< Результат контроля порогов
    std::string note;      ///< Пояснение причины уровня
    std::string display;   ///< Человекочитаемое значение
};

} // namespace grp

#endif // GRP_READING_H
