/**
 * @file IObserver.h
 * @brief Интерфейс подписчика (паттерн Observer).
 */
#ifndef GRP_IOBSERVER_H
#define GRP_IOBSERVER_H

#include "Reading.h"
#include <string>

namespace grp {

/** @brief Подписчик, получающий замеры и события монитора. */
class IObserver {
public:
    virtual ~IObserver() = default;

    /** @brief Вызывается при каждом новом замере. */
    virtual void onReading(const Reading& reading) = 0;

    /** @brief Вызывается при событии предупреждения или аварии. */
    virtual void onEvent(const std::string& message) = 0;
};

} // namespace grp

#endif // GRP_IOBSERVER_H
