#include "playlist.hpp"

#include "exceptions.hpp"

#include <algorithm>
#include <iostream>

namespace music
{

Playlist::Playlist(std::uint64_t id,
                   std::string_view title,
                   std::string_view description,
                   std::size_t trackLimit)
    : m_id{ id }
    , m_title{ title }
    , m_description{ description }
    , m_state{ PlaylistState::eDraft }
    , m_trackLimit{ trackLimit }
    , m_policy{ std::make_unique<SequentialPolicy>() }
{
    std::cout << "[Playlist] created: " << m_title << '\n';
}

Playlist::~Playlist() noexcept
{
    std::cout << "[Playlist] destroyed: " << m_title << '\n';
    // Треки не удаляем — агрегация.
}

std::string Playlist::Describe() const
{
    return "плейлист «" + m_title + "»: " + m_description
           + ", треков: " + std::to_string(m_tracks.size());
}

void Playlist::AddTrack(Track& track)
{
    if (m_tracks.size() >= m_trackLimit)
    {
        throw TrackLimitExceeded{ m_trackLimit };
    }
    const auto it = std::find_if(m_tracks.begin(), m_tracks.end(),
        [&track](const Track* t) { return t->GetId() == track.GetId(); });
    if (it != m_tracks.end())
    {
        throw DuplicateTrackError{ track.GetTitle() };
    }
    if (!track.IsAvailable())
    {
        throw TrackBlockedError{ track.GetTitle() };
    }
    m_tracks.push_back(&track);
    std::cout << "[Playlist] added track: " << track.GetTitle() << '\n';
}

void Playlist::Publish()
{
    if (m_tracks.empty())
    {
        throw EmptyPlaylistError{ m_title };
    }
    for (const Track* t : m_tracks)
    {
        if (!t->IsAvailable())
        {
            throw TrackBlockedError{ t->GetTitle() };
        }
    }
    m_state = PlaylistState::ePublished;
    std::cout << "[Playlist] published: " << m_title << '\n';
}

void Playlist::SetPolicy(std::unique_ptr<IPlaybackPolicy> policy) noexcept
{
    m_policy = std::move(policy);
    std::cout << "[Playlist] policy changed to: "
              << m_policy->Name() << '\n';
}

bool Playlist::IsAvailable() const
{
    if (m_state != PlaylistState::ePublished)
    {
        return false;
    }
    return std::all_of(m_tracks.begin(), m_tracks.end(),
        [](const Track* t) { return t->IsAvailable(); });
}

void Playlist::Play(std::string_view listener)
{
    if (!IsAvailable())
    {
        throw NotPlayableError{ m_title };
    }
    const auto order = m_policy->BuildOrder(m_tracks.size());
    std::cout << "Playlist \"" << m_title
              << "\", order: " << m_policy->Name() << '\n';
    for (std::size_t idx : order)
    {
        m_tracks[idx]->Play(listener);
    }
}

void Playlist::Stop()
{
    std::cout << "Playlist \"" << m_title << "\" stopped\n";
}

} // namespace music