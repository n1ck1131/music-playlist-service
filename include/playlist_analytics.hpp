#pragma once

#include "duration.hpp"
#include "playlist.hpp"
#include "track.hpp"
#include "track_library.hpp"

#include <cstddef>
#include <map>
#include <numeric>
#include <string>
#include <vector>

namespace music
{

// Суммарная длительность всех треков библиотеки через std::accumulate
inline Duration TotalDuration(const TrackLibrary& library)
{
    const auto& tracks = library.Tracks();
    const auto totalSeconds = std::accumulate(
        tracks.begin(), tracks.end(), std::uint64_t{ 0 },
        [](std::uint64_t acc, const std::unique_ptr<Track>& ptr)
        {
            return acc + (ptr != nullptr ? ptr->GetDuration().GetSeconds() : 0ULL);
        });
    return Duration{ totalSeconds };
}

// Суммарная длительность доступных треков
inline Duration AvailableDuration(const TrackLibrary& library)
{
    const auto& tracks = library.Tracks();
    const auto totalSeconds = std::accumulate(
        tracks.begin(), tracks.end(), std::uint64_t{ 0 },
        [](std::uint64_t acc, const std::unique_ptr<Track>& ptr)
        {
            if (ptr == nullptr || !ptr->IsAvailable())
            {
                return acc;
            }
            return acc + ptr->GetDuration().GetSeconds();
        });
    return Duration{ totalSeconds };
}

// Группировка треков по жанрам: жанр -> вектор указателей
inline std::map<std::string, std::vector<Track*>> GroupByGenre(const TrackLibrary& library)
{
    std::map<std::string, std::vector<Track*>> groups;
    for (const auto& ptr : library.Tracks())
    {
        if (ptr != nullptr)
        {
            groups[std::string{ ptr->GetGenre() }].push_back(ptr.get());
        }
    }
    return groups;
}

// Группировка по жанру с подсчётом количества (std::map + accumulate не нужен,
// но для наглядности — подсчёт через std::count_if для каждого жанра)
inline std::map<std::string, std::size_t> GenreCounts(const TrackLibrary& library)
{
    std::map<std::string, std::size_t> counts;
    for (const auto& [genre, items] : GroupByGenre(library))
    {
        counts[genre] = items.size();
    }
    return counts;
}

} // namespace music