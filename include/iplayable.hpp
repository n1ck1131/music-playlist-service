#pragma once

#include <string_view>

namespace music
{

// Интерфейс: полей нет, деструктор виртуальный,
// все методы виртуальные
class IPlayable
{
public:
    virtual ~IPlayable() = default;

    virtual void Play(std::string_view listener) = 0;
    virtual void Stop() = 0;
    virtual bool IsAvailable() const = 0;
};

} // namespace music

