/**
 * @file Statistics.h
 * @brief Производные показатели: среднее, минимум/максимум, интеграл.
 */
#ifndef GRP_STATISTICS_H
#define GRP_STATISTICS_H

#include <cstddef>
#include <vector>

namespace grp {

/**
 * @brief Накопитель статистики по одному параметру.
 */
class Statistics {
public:
    /** @brief Добавить очередное значение. */
    void add(double value);

    size_t count() const { return m_values.size(); }
    double average() const;
    double minimum() const;
    double maximum() const;

    /**
     * @brief Интегральный показатель по времени (например, м³ газа).
     * @param dt Интервал между замерами в часах.
     */
    double integral(double dt) const;

private:
    std::vector<double> m_values;
};

} // namespace grp

#endif // GRP_STATISTICS_H
