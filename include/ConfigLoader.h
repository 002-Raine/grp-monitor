/**
 * @file ConfigLoader.h
 * @brief Загрузка конфигурации датчиков из текстового файла.
 */
#ifndef GRP_CONFIGLOADER_H
#define GRP_CONFIGLOADER_H

#include "SensorConfig.h"
#include <string>
#include <vector>

namespace grp {

/**
 * @brief Читает секции [sensor] из ini-подобного файла.
 */
class ConfigLoader {
public:
    /**
     * @brief Загрузить конфигурации датчиков.
     * @param path Путь к файлу конфигурации.
     * @return Список конфигураций.
     * @throw std::runtime_error Если файл не открыт или конфигурация некорректна.
     */
    static std::vector<SensorConfig> load(const std::string& path);
};

} // namespace grp

#endif // GRP_CONFIGLOADER_H
