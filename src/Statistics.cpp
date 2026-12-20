/**
 * @file Statistics.cpp
 * @brief Реализация накопителя производных показателей.
 */
#include "Statistics.h"
#include <algorithm>
#include <numeric>

namespace grp {

void Statistics::add(double value) {
    m_values.push_back(value);
}

double Statistics::average() const {
    if (m_values.empty()) return 0.0;
    return std::accumulate(m_values.begin(), m_values.end(), 0.0) /
           static_cast<double>(m_values.size());
}

double Statistics::minimum() const {
    if (m_values.empty()) return 0.0;
    return *std::min_element(m_values.begin(), m_values.end());
}

double Statistics::maximum() const {
    if (m_values.empty()) return 0.0;
    return *std::max_element(m_values.begin(), m_values.end());
}

double Statistics::integral(double dt) const {
    // Прямоугольное интегрирование: сумма значений × интервал времени.
    double sum = 0.0;
    for (double v : m_values) sum += v * dt;
    return sum;
}

} // namespace grp
