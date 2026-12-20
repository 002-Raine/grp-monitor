/**
 * @file ISensor.h
 * @brief Интерфейс датчика технологического параметра.
 */
#ifndef GRP_ISENSOR_H
#define GRP_ISENSOR_H

#include <string>

namespace grp {

/**
 * @brief Абстрактный датчик, предоставляющий текущее значение параметра.
 *
 * Конкретные датчики создаются фабрикой SensorFactory, а монитор работает
 * только с этим интерфейсом (Factory Method).
 */
class ISensor {
public:
    virtual ~ISensor() = default;

    /** @brief Получить очередное значение (имитацию измерения). */
    virtual double read() = 0;

    /** @brief Имя параметра. */
    virtual const std::string& name() const = 0;

    /** @brief Единица измерения. */
    virtual const std::string& unit() const = 0;
};

} // namespace grp

#endif // GRP_ISENSOR_H
