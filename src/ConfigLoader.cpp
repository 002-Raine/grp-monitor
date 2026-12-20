/**
 * @file ConfigLoader.cpp
 * @brief Разбор конфигурации датчиков.
 */
#include "ConfigLoader.h"
#include <cctype>
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace grp {

namespace {

std::string trim(const std::string& s) {
    const size_t a = s.find_first_not_of(" \t\r\n");
    const size_t b = s.find_last_not_of(" \t\r\n");
    return a == std::string::npos ? std::string() : s.substr(a, b - a + 1);
}

std::string lower(std::string s) {
    for (char& c : s) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return s;
}

double parseDouble(const std::string& key, const std::string& value) {
    try {
        return std::stod(value);
    } catch (const std::exception&) {
        throw std::runtime_error("Некорректное числовое значение для '" +
                                 key + "': " + value);
    }
}

} // namespace

std::vector<SensorConfig> ConfigLoader::load(const std::string& path) {
    std::ifstream in(path);
    if (!in) {
        throw std::runtime_error("Не удалось открыть конфигурацию: " + path);
    }

    std::vector<SensorConfig> result;
    SensorConfig current;
    bool hasSection = false;
    bool kindSpecified = false;

    auto flush = [&]() {
        if (!hasSection) return;
        if (current.name.empty()) {
            throw std::runtime_error("В секции [sensor] не задано имя параметра");
        }
        // Если kind не указан, выводим его из режима контроля.
        if (!kindSpecified) {
            if (current.mode == ThresholdMode::Regulator) {
                current.kind = SensorKind::RegulatorState;
            } else if (current.mode == ThresholdMode::Valve) {
                current.kind = SensorKind::SafetyValve;
            }
        }
        result.push_back(current);
    };

    std::string line;
    while (std::getline(in, line)) {
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;

        if (line == "[sensor]") {
            flush();
            current = SensorConfig{};
            hasSection = true;
            kindSpecified = false;
            continue;
        }

        const auto eq = line.find('=');
        if (eq == std::string::npos || !hasSection) continue;

        const std::string key = trim(line.substr(0, eq));
        const std::string val = trim(line.substr(eq + 1));

        if (key == "name") {
            current.name = val;
        } else if (key == "unit") {
            current.unit = val;
        } else if (key == "kind") {
            const std::string v = lower(val);
            if (v == "analog") current.kind = SensorKind::Analog;
            else if (v == "filter") current.kind = SensorKind::Filter;
            else if (v == "regulator") current.kind = SensorKind::RegulatorState;
            else if (v == "valve") current.kind = SensorKind::SafetyValve;
            else throw std::runtime_error("Неизвестный тип датчика: " + val);
            kindSpecified = true;
        } else if (key == "mode") {
            const std::string v = lower(val);
            if (v == "range") current.mode = ThresholdMode::Range;
            else if (v == "percent") current.mode = ThresholdMode::Percent;
            else if (v == "upper") current.mode = ThresholdMode::Upper;
            else if (v == "regulator") current.mode = ThresholdMode::Regulator;
            else if (v == "valve") current.mode = ThresholdMode::Valve;
            else throw std::runtime_error("Неизвестный режим контроля: " + val);
        } else if (key == "nominal") {
            current.nominal = parseDouble(key, val);
        } else if (key == "min") {
            current.minValue = parseDouble(key, val);
        } else if (key == "max") {
            current.maxValue = parseDouble(key, val);
        } else if (key == "warnMin") {
            current.warnMin = parseDouble(key, val);
        } else if (key == "warnMax") {
            current.warnMax = parseDouble(key, val);
        } else if (key == "warnPct") {
            current.warnPct = parseDouble(key, val);
        } else if (key == "alarmPct") {
            current.alarmPct = parseDouble(key, val);
        } else if (key == "upperWarn") {
            current.upperWarn = parseDouble(key, val);
        } else if (key == "upperAlarm") {
            current.upperAlarm = parseDouble(key, val);
        }
    }
    flush();

    if (result.empty()) {
        throw std::runtime_error("Конфигурация не содержит датчиков");
    }
    return result;
}

} // namespace grp
