#include "audio_file.hpp"

#include <iostream>

namespace music
{

AudioFile::AudioFile(std::string_view path,
                     std::string_view format,
                     std::uint64_t sizeBytes)
    : m_path{ path }
    , m_format{ format }
    , m_sizeBytes{ sizeBytes }
{
    std::cout << "[AudioFile] created: " << m_path << '\n';
}

AudioFile::~AudioFile() noexcept
{
    std::cout << "[AudioFile] destroyed: " << m_path << '\n';
}

std::string AudioFile::Describe() const
{
    return "аудиофайл " + m_path + " (" + m_format + ")";
}

bool AudioFile::IsSupportedFormat() const
{
    return m_format == "mp3" || m_format == "m4a" || m_format == "ogg";
}

bool AudioFile::IsWithinSizeLimit() const
{
    return m_sizeBytes <= MAX_SIZE_BYTES;
}

} // namespace music