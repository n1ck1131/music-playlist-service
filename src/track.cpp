#include "track.hpp"

#include "exceptions.hpp"

#include <iostream>

namespace music
{

Track::Track(std::uint64_t id,
             std::string_view artist,
             std::string_view title,
             std::string_view genre,
             std::uint32_t durationSec,
             std::string_view filePath,
             std::string_view fileFormat,
             std::uint64_t fileSizeBytes)
    : m_id{ id }
    , m_artist{ artist }
    , m_title{ title }
    , m_genre{ genre }
    , m_durationSec{ durationSec }
    , m_state{ TrackState::eAvailable }
    , m_audioFile{ filePath, fileFormat, fileSizeBytes }
{
    std::cout << "[Track] created: " << m_artist << " - " << m_title << '\n';
}

Track::~Track() noexcept
{
    std::cout << "[Track] destroyed: " << m_artist << " - " << m_title << '\n';
}

std::string Track::Describe() const
{
    return "трек «" + m_title + "», исполнитель " + m_artist;
}

bool Track::IsAvailable() const
{
    return m_state == TrackState::eAvailable;
}

void Track::Play(std::string_view listener)
{
    if (!IsAvailable())
    {
        throw TrackBlockedError{ m_title };
    }
    std::cout << "  playing: " << m_artist << " - " << m_title
              << " (listener: " << listener << ")\n";
}

void Track::Stop()
{
    std::cout << "  stopped: " << m_title << '\n';
}

void Track::Block()
{
    m_state = TrackState::eBlocked;
    std::cout << "[Track] blocked: " << m_title << '\n';
}

} // namespace music