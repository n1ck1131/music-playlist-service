//Duration — значимый класс с операторами
#pragma once

#include <compare>
#include <cstdint>
#include <ostream>

namespace music
{

// Значимый класс: длительность в секундах.
// Демонстрирует перегрузку арифметики и сравнений.
class Duration
{
private:
    std::uint64_t m_seconds{ 0 };

public:
    Duration() = default;

    // explicit запрещает неявное превращение числа в Duration:
    // Duration d = 5; не скомпилируется.
    explicit Duration(std::uint64_t seconds)
        : m_seconds{ seconds }
    {}

    // Конструктор от минут и секунд — перегрузка конструктора
    // (в ЛР2 уже было, здесь только напоминание).
    Duration(std::uint64_t minutes, std::uint64_t seconds)
        : m_seconds{ minutes * 60 + seconds }
    {}

    [[nodiscard]] std::uint64_t GetSeconds() const { return m_seconds; }

    // Составное присваивание — метод: меняет левый объект.
    Duration& operator+=(Duration other)
    {
        m_seconds += other.m_seconds;
        return *this;
    }

    // Бинарные операторы — свободные функции: оба операнда равноправны.
    friend Duration operator+(Duration left, Duration right)
    {
        left += right;
        return left;
    }

    friend Duration operator*(Duration duration, std::uint64_t count)
    {
        duration.m_seconds *= count;
        return duration;
    }

    // Чтобы работало и 12 * duration
    friend Duration operator*(std::uint64_t count, Duration duration)
    {
        return duration * count;
    }

    // C++20: «космический корабль» с = default даёт все шесть сравнений.
    // Равенство тоже выводится из <=>, но == можно оставить явно
    // для читаемости (и для совместимости со старым кодом).
    auto operator<=>(const Duration&) const = default;
    bool operator==(const Duration&) const = default;

    // Оператор вывода: свободная функция, но ей нужен доступ к m_seconds,
    // поэтому класс объявляет её другом.
    friend std::ostream& operator<<(std::ostream& out, Duration duration)
    {
        const auto minutes = duration.m_seconds / 60;
        const auto seconds = duration.m_seconds % 60;
        return out << minutes << " мин " << seconds << " с";
    }
};

} // namespace music