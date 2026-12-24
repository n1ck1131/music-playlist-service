#include "algorithms.hpp"
#include "audio_file.hpp"
#include "base_entity.hpp"
#include "catalog.hpp"
#include "duration.hpp"
#include "exceptions.hpp"
#include "free_functions.hpp"
#include "iplayable.hpp"
#include "playback_policy.hpp"
#include "playlist.hpp"
#include "track.hpp"

#include <iostream>
#include <memory>
#include <vector>

using music::AudioFile;
using music::BaseEntity;
using music::Catalog;
using music::DomainError;
using music::Duration;
using music::FindTrack;
using music::IPlayable;
using music::Percent;
using music::Playlist;
using music::Track;

namespace
{

void Separator(const char* title)
{
    std::cout << "\n===== " << title << " =====\n";
}

} // namespace

int main()
{
    Separator("1. Duration: operators +, +=, *, ==, <, <<");
    Duration t1{ 3, 30 };            // 3 мин 30 с
    Duration t2{ 210 };              // 210 с = 3 мин 30 с
    Duration total = t1 + t2;
    total += Duration{ 0, 30 };
    std::cout << "t1 = " << t1 << '\n';
    std::cout << "t2 = " << t2 << '\n';
    std::cout << "t1 + t2 + 30s = " << total << '\n';
    std::cout << "t1 * 2 = " << (t1 * 2) << '\n';
    std::cout << "2 * t1 = " << (2 * t1) << '\n';
    std::cout << std::boolalpha;
    std::cout << "t1 == t2: " << (t1 == t2) << '\n';
    std::cout << "t1 < Duration{300}: " << (t1 < Duration{ 300 }) << '\n';

    Separator("2. Track and Playlist: ==, <=>, <<");
    Track track1{ 1, "Queen", "Bohemian Rhapsody", "Rock", 355,
                  "/music/queen.mp3", "mp3", 8ULL * 1024 * 1024 };
    Track track2{ 2, "Daft Punk", "Get Lucky", "Electronic", 369,
                  "/music/daft_punk.m4a", "m4a", 9ULL * 1024 * 1024 };
    Track track1Copy{ 1, "Queen", "Bohemian Rhapsody", "Rock", 355,
                      "/music/queen2.mp3", "mp3", 8ULL * 1024 * 1024 };

    std::cout << "track1 == track1Copy (same id): " << (track1 == track1Copy) << '\n';
    std::cout << "track1 == track2: " << (track1 == track2) << '\n';
    std::cout << "track1 < track2: " << (track1 < track2) << '\n';
    std::cout << "track1 via operator<<: " << track1 << '\n';

    Playlist playlist1{ 100, "My Favorite", "Best of all time", 5 };
    Playlist playlist2{ 100, "Copy", "Copy of the same id", 5 };
    std::cout << "playlist1 == playlist2 (same id): " << (playlist1 == playlist2) << '\n';
    std::cout << "playlist1 via operator<<: " << playlist1 << '\n';

    Separator("3. Overloaded FindTrack: by title and by id");
    std::vector<Track*> allTracks{ &track1, &track2 };
    if (auto* found = FindTrack(allTracks, "Get Lucky"))
    {
        std::cout << "by title: " << found->Describe() << '\n';
    }
    if (auto* found = FindTrack(allTracks, std::uint64_t{ 1 }))
    {
        std::cout << "by id:    " << found->Describe() << '\n';
    }

    Separator("4. operator<< through BaseEntity&: late binding inside");
    std::vector<BaseEntity*> entities{ &track1, &track2, &playlist1 };
    for (BaseEntity* entity : entities)
    {
        std::cout << *entity << '\n'; // operator<<(ostream&, BaseEntity&) -> Describe()
    }

    Separator("5. Percent: templated function with Numeric concept");
    const std::size_t published = 2;
    const std::size_t totalPlaylists = 5;
    std::cout << "published share: "
              << Percent<std::size_t>(published, totalPlaylists) << "%\n";
    std::cout << "float share: " << Percent(1.5, 6.0) << "%\n";
    // Недопустимый тип — закомментировано для отчёта:
    // Percent(std::string{ "3" }, std::string{ "12" });
    // g++: error: constraints not satisfied
    // MSVC: error C7602: "Percent": связанные ограничения не соблюдаются

    Separator("6. Catalog<T>: templated class with derived_from");
    Catalog<Track> trackCatalog{ "All tracks" };
    trackCatalog.Add(std::make_unique<Track>(
        3, "Nirvana", "Teen Spirit", "Grunge", 301,
        "/music/nirvana.ogg", "ogg", 7ULL * 1024 * 1024));
    trackCatalog.Add(std::make_unique<Track>(
        4, "Radiohead", "Creep", "Alt Rock", 238,
        "/music/creep.mp3", "mp3", 6ULL * 1024 * 1024));
    std::cout << "trackCatalog size: " << trackCatalog.Size() << '\n';
    std::cout << "trackCatalog[0]: " << trackCatalog[0] << '\n';

    Catalog<IPlayable> mainCatalog{ "Main" };
    mainCatalog.TakeAll(trackCatalog); // U = Track, T = IPlayable
    std::cout << "after TakeAll: mainCatalog=" << mainCatalog.Size()
              << ", trackCatalog=" << trackCatalog.Size() << '\n';

    Catalog<Playlist> playlistCatalog{ "Playlists" };
    playlistCatalog.Add(std::make_unique<Playlist>(
        200, "Rock", "Rock classics", 10));
    mainCatalog.TakeAll(playlistCatalog); // U = Playlist, T = IPlayable
    std::cout << "after second TakeAll: mainCatalog=" << mainCatalog.Size() << '\n';

    // Недопустимый вызов — закомментировано для отчёта:
    // mainCatalog.TakeAll(trackCatalog); // здесь U=Track, T=IPlayable — ok
    // Catalog<Track> catalogOfBooks{ "Books" };
    // catalogOfBooks.TakeAll(playlistCatalog); // не скомпилируется: Playlist не Track

    Separator("End of demo");
    return 0;
}