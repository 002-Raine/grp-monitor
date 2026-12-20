/**
 * @file Logger.h
 * @brief Подписчик, ведущий полный журнал замеров и событий.
 */
#ifndef GRP_LOGGER_H
#define GRP_LOGGER_H

#include "IObserver.h"
#include <cstddef>
#include <fstream>
#include <string>

namespace grp {

/**
 * @brief Наблюдатель, записывающий данные в файл и события в консоль.
 *
 * Полный журнал всех замеров и событий пишется в текстовый файл.
 * В консоль дублируются события предупреждений/аварий и сообщения
 * onEvent, чтобы оператор сразу видел отклонения.
 */
class Logger : public IObserver {
public:
    /**
     * @brief Открыть журнал.
     * @param logFile Путь к файлу (пустая строка — без файла).
     * @param console Дублировать ли события в консоль.
     * @param truncate Очистить существующий файл при открытии.
     */
    Logger(const std::string& logFile, bool console, bool truncate = false);
    ~Logger() override;

    void onReading(const Reading& reading) override;
    void onEvent(const std::string& message) override;

    size_t readingCount() const { return m_readings; }
    size_t eventCount() const { return m_events; }

private:
    std::ofstream m_file;
    bool m_console;
    size_t m_readings = 0;
    size_t m_events = 0;

    void writeLine(const std::string& line, bool console);
};

} // namespace grp

#endif // GRP_LOGGER_H
