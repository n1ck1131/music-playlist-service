#pragma once

#include <cstddef>
#include <stdexcept>
#include <string>
#include <string_view>

namespace music
{

class DomainError : public std::runtime_error
{
public:
    using std::runtime_error::runtime_error;
};

class EmptyPlaylistError : public DomainError
{
public:
    explicit EmptyPlaylistError(std::string_view title)
        : DomainError{ "пустой плейлист: " + std::string(title) }
    {}
};

class DuplicateTrackError : public DomainError
{
public:
    explicit DuplicateTrackError(std::string_view title)
        : DomainError{ "трек уже есть: " + std::string(title) }
    {}
};

class TrackLimitExceeded : public DomainError
{
public:
    explicit TrackLimitExceeded(std::size_t limit)
        : DomainError{ "превышен лимит: " + std::to_string(limit) }
    {}
};

class TrackBlockedError : public DomainError
{
public:
    explicit TrackBlockedError(std::string_view title)
        : DomainError{ "трек недоступен: " + std::string(title) }
    {}
};

class NotPlayableError : public DomainError
{
public:
    explicit NotPlayableError(std::string_view title)
        : DomainError{ "нельзя включить: " + std::string(title) }
    {}
};

} // namespace music