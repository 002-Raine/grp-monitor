/**
 * @file Logger.cpp
 * @brief Реализация журналирования и консольных уведомлений.
 */
#include "Logger.h"
#include <chrono>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace grp {

namespace {

std::string timestamp() {
    const auto now = std::chrono::system_clock::to_time_t(
        std::chrono::system_clock::now());
    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &now);
#else
    localtime_r(&now, &tm);
#endif
    std::ostringstream os;
    os << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    return os.str();
}

const char* levelName(Level level) {
    switch (level) {
        case Level::Normal: return "НОРМА";
        case Level::Warning: return "ПРЕДУПР.";
        case Level::Alarm: return "АВАРИЯ";
    }
    return "?";
}

} // namespace

Logger::Logger(const std::string& logFile, bool console, bool truncate)
    : m_console(console) {
    if (!logFile.empty()) {
        m_file.open(logFile,
                    truncate ? (std::ios::out | std::ios::trunc)
                             : (std::ios::out | std::ios::app));
    }
}

Logger::~Logger() {
    if (m_file.is_open()) m_file.close();
}

void Logger::writeLine(const std::string& line, bool console) {
    if (m_file.is_open()) {
        m_file << line << '\n';
    }
    if (m_console && console) {
        std::cout << line << '\n';
    }
}

void Logger::onReading(const Reading& r) {
    ++m_readings;
    std::ostringstream os;
    os << "[" << timestamp() << "] " << levelName(r.level)
       << " | " << r.name << " = ";
    if (!r.display.empty()) {
        os << r.display;
    } else {
        os << std::setprecision(6) << r.value;
    }
    if (!r.unit.empty()) os << " " << r.unit;
    if (!r.note.empty() && r.note != r.display) os << " | " << r.note;
    // Полный журнал значений пишется в файл; в консоли остаются события.
    writeLine(os.str(), false);
}

void Logger::onEvent(const std::string& message) {
    ++m_events;
    std::ostringstream os;
    os << "[" << timestamp() << "] СОБЫТИЕ | " << message;
    // В консоль оператора выводятся тревожные события; восстановления
    // остаются в полном файле журнала.
    const bool important = message.rfind("ВОССТАНОВЛЕНИЕ", 0) != 0;
    writeLine(os.str(), important);
}

} // namespace grp
