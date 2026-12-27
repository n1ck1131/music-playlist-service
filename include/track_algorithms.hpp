#pragma once

#include "track_library.hpp"

#include <algorithm>
#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

namespace music
{

// Поиск первого трека по предикату (лямбда)
inline Track* FindFirstTrack(const TrackLibrary& library,
                             const auto& predicate)
{
    const auto& tracks = library.Tracks();
    const auto it = std::find_if(tracks.begin(), tracks.end(),
        [&predicate](const std::unique_ptr<Track>& ptr)
        {
            return ptr != nullptr && predicate(*ptr);
        });
    return it == tracks.end() ? nullptr : it->get();
}

// Подсчёт треков по предикату
inline std::size_t CountTracks(const TrackLibrary& library,
                               const auto& predicate)
{
    const auto& tracks = library.Tracks();
    return static_cast<std::size_t>(
        std::count_if(tracks.begin(), tracks.end(),
            [&predicate](const std::unique_ptr<Track>& ptr)
            {
                return ptr != nullptr && predicate(*ptr);
            }));
}

// Проверка: есть ли хотя бы один / все ли удовлетворяют условию
inline bool AnyTrack(const TrackLibrary& library, const auto& predicate)
{
    const auto& tracks = library.Tracks();
    return std::any_of(tracks.begin(), tracks.end(),
        [&predicate](const std::unique_ptr<Track>& ptr)
        {
            return ptr != nullptr && predicate(*ptr);
        });
}

inline bool AllTracks(const TrackLibrary& library, const auto& predicate)
{
    const auto& tracks = library.Tracks();
    return std::all_of(tracks.begin(), tracks.end(),
        [&predicate](const std::unique_ptr<Track>& ptr)
        {
            return ptr != nullptr && predicate(*ptr);
        });
}

// Фильтрация: вернуть сырые указатели на подходящие треки
inline std::vector<Track*> FilterTracks(const TrackLibrary& library,
                                        const auto& predicate)
{
    std::vector<Track*> result;
    const auto& tracks = library.Tracks();
    std::copy_if(tracks.begin(), tracks.end(), std::back_inserter(result),
        [&predicate](const std::unique_ptr<Track>& ptr)
        {
            return ptr != nullptr && predicate(*ptr);
        });
    // copy_if копирует unique_ptr? Нет: выше back_inserter в vector<Track*> не скомпилируется.
    return result;
}

// Правильная версия фильтрации через transform/copy_if в vector<Track*>
inline std::vector<Track*> FilterTracks(const TrackLibrary& library,
                                        const auto& predicate)
{
    std::vector<Track*> result;
    for (const auto& ptr : library.Tracks())
    {
        if (ptr != nullptr && predicate(*ptr))
        {
            result.push_back(ptr.get());
        }
    }
    return result;
}

// Трансформация: собрать названия всех треков
inline std::vector<std::string> CollectTitles(const TrackLibrary& library)
{
    std::vector<std::string> titles;
    const auto& tracks = library.Tracks();
    titles.reserve(tracks.size());
    std::transform(tracks.begin(), tracks.end(), std::back_inserter(titles),
        [](const std::unique_ptr<Track>& ptr)
        {
            return ptr != nullptr ? std::string{ ptr->GetTitle() } : std::string{};
        });
    return titles;
}

// Сортировка копии указателей по длительности (лямбда-компаратор)
inline std::vector<Track*> SortedByDuration(const TrackLibrary& library,
                                            bool ascending = true)
{
    std::vector<Track*> result;
    result.reserve(library.Tracks().size());
    for (const auto& ptr : library.Tracks())
    {
        if (ptr != nullptr)
        {
            result.push_back(ptr.get());
        }
    }

    if (ascending)
    {
        std::sort(result.begin(), result.end(),
            [](const Track* a, const Track* b)
            {
                return a->GetDuration() < b->GetDuration();
            });
    }
    else
    {
        std::sort(result.begin(), result.end(),
            [](const Track* a, const Track* b)
            {
                return a->GetDuration() > b->GetDuration();
            });
    }
    return result;
}

} // namespace music