#pragma once

#include "base_entity.hpp"
#include "playlist.hpp"
#include "track.hpp"

#include <cstdint>
#include <ostream>
#include <string_view>
#include <vector>

namespace music
{

// ---- Перегрузка функций: поиск трека ----
// Одна и та же функция, разные параметры. Компилятор выбирает версию
// по типам аргументов. Тип возвращаемого значения в выборе не участвует.

// Поиск по названию
inline Track* FindTrack(const std::vector<Track*>& tracks, std::string_view title)
{
    for (Track* track : tracks)
    {
        if (track != nullptr && track->GetTitle() == title)
        {
            return track;
        }
    }
    return nullptr;
}

// Поиск по идентификатору
inline Track* FindTrack(const std::vector<Track*>& tracks, std::uint64_t id)
{
    for (Track* track : tracks)
    {
        if (track != nullptr && track->GetId() == id)
        {
            return track;
        }
    }
    return nullptr;
}

// ---- Перегрузка operator<< для иерархии ----
// Оператор не может быть виртуальным: это свободная функция.
// Позднее связывание внутри — через виртуальный Describe().
inline std::ostream& operator<<(std::ostream& out, const BaseEntity& entity)
{
    return out << entity.Describe();
}

} // namespace music