#pragma once

#include "iplayable.hpp"

#include <concepts>
#include <cstddef>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace music
{

// Шаблонный класс. Ограничение: T — наследник IPlayable.
// Обычные методы: Add, Size, operator[], CountAvailable, ReleaseAll.
// Шаблонный метод: TakeAll<U>.
template <typename T>
    requires std::derived_from<T, IPlayable>
class Catalog
{
private:
    std::string m_name;
    std::vector<std::unique_ptr<T>> m_items;

public:
    explicit Catalog(std::string_view name)
        : m_name{ name }
    {}

    void Add(std::unique_ptr<T> item)
    {
        m_items.push_back(std::move(item));
    }

    [[nodiscard]] std::size_t Size() const
    {
        return m_items.size();
    }

    T& operator[](std::size_t index)
    {
        return *m_items.at(index);
    }

    const T& operator[](std::size_t index) const
    {
        return *m_items.at(index);
    }

    // Обычный метод: проверяет IsAvailable() — метод интерфейса IPlayable
    [[nodiscard]] std::size_t CountAvailable() const
    {
        std::size_t count = 0;
        for (const auto& item : m_items)
        {
            if (item->IsAvailable())
            {
                ++count;
            }
        }
        return count;
    }

    // Обычный метод: отдать всё, остаться пустым
    std::vector<std::unique_ptr<T>> ReleaseAll()
    {
        return std::exchange(m_items, {});
    }

    // Шаблонный метод: свой параметр U, помимо T.
    // U — наследник T (или сам T). Например,
    // Catalog<IPlayable>.TakeAll(Catalog<Track>&) — забрать треки.
    template <typename U>
        requires std::derived_from<U, T>
    void TakeAll(Catalog<U>& other)
    {
        for (auto& item : other.ReleaseAll())
        {
            m_items.push_back(std::move(item));
        }
    }
};

} // namespace music