/**
 * @file main.cpp
 * @brief Точка входа системы регистрации и мониторинга параметров ГРП.
 *
 * Вариант 8. Газорегуляторный пункт (ГРП).
 * Запуск: grp-monitor <config.ini> [циклы] [--report]
 */
#include "ConfigLoader.h"
#include "Logger.h"
#include "Monitor.h"
#include "SensorFactory.h"
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace grp;

namespace {

void printUsage(const char* program) {
    std::cerr << "Использование: " << program
              << " <config.ini> [число циклов] [--report]\n"
              << "  --report — сформировать отчёт без интерактивного запроса\n";
}

bool askYesNo() {
    std::cout << "\nСформировать отчёт по накопленным данным? [y/N]: ";
    std::string answer;
    if (!std::getline(std::cin, answer)) return false;
    std::transform(answer.begin(), answer.end(), answer.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return !answer.empty() && (answer[0] == 'y' || answer[0] == '1');
}

} // namespace

int main(int argc, char* argv[]) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    const std::string configPath = (argc >= 2) ? argv[1] : "config/grp.ini";
    const int cycles = (argc >= 3) ? std::atoi(argv[2]) : 30;
    bool autoReport = false;
    if (argc >= 4) {
        const std::string option = argv[3];
        if (option == "--report") {
            autoReport = true;
        } else {
            printUsage(argv[0]);
            return 2;
        }
    }
    if (cycles <= 0) {
        std::cerr << "Число циклов должно быть положительным.\n";
        return 2;
    }

    try {
        const auto configs = ConfigLoader::load(configPath);

        Monitor monitor;
        auto logger = std::make_shared<Logger>("grp.log", true, true /* truncate */);
        monitor.attach(logger);

        unsigned seed = 1000;
        for (const auto& cfg : configs) {
            auto sensor = SensorFactory::create(cfg, seed++);
            monitor.addSensor(std::move(sensor), cfg);
        }

        std::cout << "=== Система мониторинга ГРП ===\n";
        std::cout << "Датчиков: " << monitor.sensorCount()
                  << ", циклов опроса: " << cycles << '\n';
        std::cout << "Полный журнал значений и событий: grp.log\n\n";

        for (int i = 0; i < cycles; ++i) {
            monitor.pollOnce();
        }

        const double dtHours = 1.0 / 60.0;  // интервал опроса — одна минута
        const bool makeReport = autoReport || askYesNo();

        if (makeReport) {
            const std::string report = monitor.buildReport(dtHours);
            std::cout << '\n' << report;
            std::ofstream out("report.txt", std::ios::out | std::ios::trunc);
            if (!out) {
                throw std::runtime_error("Не удалось открыть report.txt для записи");
            }
            out << report;
            out.close();
            std::cout << "\nОтчёт сохранён в report.txt\n";
        } else {
            std::cout << "Отчёт не сформирован.\n";
        }

        std::cout << "Журнал: grp.log (замеров: " << logger->readingCount()
                  << ", событий: " << logger->eventCount() << ")\n";
        return 0;
    } catch (const std::exception& ex) {
        std::cerr << "Ошибка: " << ex.what() << '\n';
        return 1;
    }
}
