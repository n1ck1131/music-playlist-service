#pragma once

#include <concepts>
#include <stdexcept>

namespace music
{

// Свой концепт: числовой тип (целый или с плавающей точкой).
template <typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

// Шаблонная функция: процент part от whole.
// Ограничение — концепт Numeric. Без него шаблон принял бы что угодно
// и падал бы внутри тела при static_cast.
template <Numeric T>
[[nodiscard]] double Percent(T part, T whole)
{
    if (whole == 0)
    {
        throw std::invalid_argument{ "Percent: whole == 0" };
    }
    return 100.0 * static_cast<double>(part) / static_cast<double>(whole);
}

} // namespace music