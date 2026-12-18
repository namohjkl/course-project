#pragma once

#include <concepts>
#include <stdexcept>

namespace tournament
{

// Концепт C++20: допускает только целые числа и числа с плавающей точкой.
template <typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

// Свободная шаблонная функция: вычисляет процент набранных побед или очков.
template <Numeric T>
[[nodiscard]] double WinRatePercent(T scored, T possible)
{
    if (possible <= 0)
    {
        throw std::invalid_argument{ "WinRatePercent: possible must be positive" };
    }
    return 100.0 * static_cast<double>(scored) / static_cast<double>(possible);
}

} // namespace tournament
