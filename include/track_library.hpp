#pragma once

#include "track.hpp"

#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

namespace music
{

// Библиотека треков: владеет треками (composition через unique_ptr),
// а индексы хранят невладеющие сырые указатели (aggregation).
class TrackLibrary
{
private:
    std::vector<std::unique_ptr<Track>> m_tracks;
    std::unordered_map<std::uint64_t, Track*> m_byId;
    std::map<std::string, std::vector<Track*>, std::less<>> m_byGenre;

public:
    TrackLibrary() = default;
    ~TrackLibrary() noexcept = default;

    TrackLibrary(const TrackLibrary&) = delete;
    TrackLibrary(TrackLibrary&&) noexcept = default;
    TrackLibrary& operator=(const TrackLibrary&) = delete;
    TrackLibrary& operator=(TrackLibrary&&) noexcept = default;

    void Add(std::unique_ptr<Track> track)
    {
        if (track == nullptr)
        {
            return;
        }
        Track* raw = track.get();
        m_byId.emplace(raw->GetId(), raw);
        m_byGenre[std::string{ raw->GetGenre() }].push_back(raw);
        m_tracks.push_back(std::move(track));
    }

    [[nodiscard]] std::size_t Size() const noexcept
    {
        return m_tracks.size();
    }

    [[nodiscard]] bool Empty() const noexcept
    {
        return m_tracks.empty();
    }

    [[nodiscard]] const std::vector<std::unique_ptr<Track>>& Tracks() const noexcept
    {
        return m_tracks;
    }

    [[nodiscard]] Track* FindById(std::uint64_t id) const
    {
        const auto it = m_byId.find(id);
        return it == m_byId.end() ? nullptr : it->second;
    }

    [[nodiscard]] const std::vector<Track*>* FindByGenre(std::string_view genre) const
    {
        const auto it = m_byGenre.find(std::string{ genre });
        return it == m_byGenre.end() ? nullptr : &it->second;
    }

    [[nodiscard]] std::vector<std::string> Genres() const
    {
        std::vector<std::string> result;
        result.reserve(m_byGenre.size());
        for (const auto& [genre, items] : m_byGenre)
        {
            result.push_back(genre);
        }
        return result;
    }
};

} // namespace music