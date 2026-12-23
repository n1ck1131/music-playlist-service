#pragma once
#include <string>

namespace music
{

class BaseEntity
{
public:
    virtual ~BaseEntity() = default;

    // Невиртуальный: раннее связывание.
    // При вызове через BaseEntity& вернёт именно "сущность",
    // даже если объект — Playlist.
    std::string GetKind() const
    {
        return "сущность";
    }

    // Виртуальный: позднее связывание.
    virtual std::string Describe() const = 0;
};

} // namespace music