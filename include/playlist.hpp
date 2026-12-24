#pragma once

#include "base_entity.hpp"
#include "iplayable.hpp"
#include "playback_policy.hpp"
#include "track.hpp"

#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>
#include <ostream>

namespace music
{

enum class PlaylistState
{
    eDraft,
    ePublished,
    eBlocked
};

// Множественное наследование: BaseEntity + IPlayable.
// Агрегация: хранит Track* (созданы снаружи).
// Конфигурирование: unique_ptr<IPlaybackPolicy>.
class Playlist : public BaseEntity, public IPlayable
{
public:
    static constexpr std::size_t DEFAULT_TRACK_LIMIT = 50;

private:
    std::uint64_t m_id;
    std::string m_title;
    std::string m_description;
    PlaylistState m_state;
    std::vector<Track*> m_tracks; // агрегация
    std::size_t m_trackLimit;
    std::unique_ptr<IPlaybackPolicy> m_policy; // объект поведения

public:
    Playlist(std::uint64_t id,
             std::string_view title,
             std::string_view description,
             std::size_t trackLimit = DEFAULT_TRACK_LIMIT);

    ~Playlist() noexcept override;

    Playlist(const Playlist&) = delete;
    Playlist(Playlist&&) noexcept = delete;
    Playlist& operator=(const Playlist&) = delete;
    Playlist& operator=(Playlist&&) noexcept = delete;

    std::string GetKind() const { return "плейлист"; }

    std::string Describe() const override;

    void AddTrack(Track& track);
    void Publish();
    void SetPolicy(std::unique_ptr<IPlaybackPolicy> policy) noexcept;

    void Play(std::string_view listener) override;
    void Stop() override;
    bool IsAvailable() const override;
    
    bool operator==(const Playlist& other) const
    {
        return m_id == other.m_id;
    }

    auto operator<=>(const Playlist& other) const
    {
        return m_id <=> other.m_id;
    }
};

} // namespace music

namespace music
{

inline std::ostream& operator<<(std::ostream& out, const Playlist& playlist)
{
    return out << playlist.Describe();
}

} // namespace music