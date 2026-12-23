#pragma once

#include "base_entity.hpp"

#include <cstdint>
#include <string>
#include <string_view>

namespace music
{

class AudioFile : public BaseEntity
{
public:
    static constexpr std::uint64_t MAX_SIZE_BYTES = 20ULL * 1024 * 1024;

private:
    std::string m_path;
    std::string m_format;
    std::uint64_t m_sizeBytes;

public:
    AudioFile(std::string_view path,
              std::string_view format,
              std::uint64_t sizeBytes);

    ~AudioFile() noexcept override;

    AudioFile(const AudioFile&) = default;
    AudioFile(AudioFile&&) noexcept = default;
    AudioFile& operator=(const AudioFile&) = delete;
    AudioFile& operator=(AudioFile&&) noexcept = delete;

    std::string GetKind() const { return "аудиофайл"; }

    std::string Describe() const override;

    std::string_view GetPath() const { return m_path; }
    std::string_view GetFormat() const { return m_format; }
    std::uint64_t GetSizeBytes() const { return m_sizeBytes; }

    [[nodiscard]] bool IsSupportedFormat() const;
    [[nodiscard]] bool IsWithinSizeLimit() const;
};

} // namespace music
