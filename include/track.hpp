#pragma once

#include "audio_file.hpp"
#include "base_entity.hpp"
#include "iplayable.hpp"
#include "duration.hpp"

#include <cstdint>
#include <string>
#include <string_view>
#include <ostream>

namespace music
{

enum class TrackState
{
    eAvailable,
    eBlocked,
    eDeleted
};

// Множественное наследование: BaseEntity (состояние, Describe)
// + IPlayable (контракт воспроизведения).
class Track : public BaseEntity, public IPlayable
{
private:
    std::uint64_t m_id;
    std::string m_artist;
    std::string m_title;
    std::string m_genre;
    std::uint32_t m_durationSec;
    TrackState m_state;

    AudioFile m_audioFile; // композиция: часть неотделима от целого

public:
    Track(std::uint64_t id,
          std::string_view artist,
          std::string_view title,
          std::string_view genre,
          std::uint32_t durationSec,
          std::string_view filePath,
          std::string_view fileFormat,
          std::uint64_t fileSizeBytes);

    ~Track() noexcept override;

    Track(const Track&) = delete;
    Track(Track&&) noexcept = delete;
    Track& operator=(const Track&) = delete;
    Track& operator=(Track&&) noexcept = delete;

    std::string GetKind() const { return "трек"; }

    std::string Describe() const override;

    std::uint64_t GetId() const { return m_id; }
    std::string_view GetTitle() const { return m_title; }
    std::string_view GetArtist() const { return m_artist; }
    const AudioFile& GetAudioFile() const { return m_audioFile; }
    

    void Play(std::string_view listener) override;
    void Stop() override;
    bool IsAvailable() const override;

    std::string_view GetGenre() const { return m_genre; }

    void Block();
    
     [[nodiscard]] Duration GetDuration() const
    {
        return Duration{ m_durationSec };
    }


        // Перегрузка сравнения: треки равны по id.
    bool operator==(const Track& other) const
    {
        return m_id == other.m_id;
    }   

    // C++20: <=> даёт все шесть сравнений, согласован с ==.
    auto operator<=>(const Track& other) const
    {
        return m_id <=> other.m_id;
    }
};

} // namespace music

namespace music
{

// Свободная функция, не друг: использует публичный Describe().
// Виртуальность Describe() даёт позднее связывание внутри.
inline std::ostream& operator<<(std::ostream& out, const Track& track)
{
    return out << track.Describe();
}

} // namespace music