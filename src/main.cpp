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
#include "playlist_analytics.hpp"
#include "track.hpp"
#include "track_algorithms.hpp"
#include "track_library.hpp"

#include <algorithm>
#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <vector>

using music::AudioFile;
using music::Catalog;
using music::Duration;
using music::IPlayable;
using music::Playlist;
using music::Track;
using music::TrackLibrary;

namespace
{

void Separator(const char* title)
{
    std::cout << "\n===== " << title << " =====\n";
}

} // namespace

int main()
{
    Separator("1. TrackLibrary: vector, unordered_map, map");
    TrackLibrary library;
    library.Add(std::make_unique<Track>(
        1, "Queen", "Bohemian Rhapsody", "Rock", Duration{ 355 },
        "/music/queen.mp3", "mp3", 8ULL * 1024 * 1024));
    library.Add(std::make_unique<Track>(
        2, "Daft Punk", "Get Lucky", "Electronic", Duration{ 369 },
        "/music/daft_punk.m4a", "m4a", 9ULL * 1024 * 1024));
    library.Add(std::make_unique<Track>(
        3, "Nirvana", "Teen Spirit", "Grunge", Duration{ 301 },
        "/music/nirvana.ogg", "ogg", 7ULL * 1024 * 1024));
    library.Add(std::make_unique<Track>(
        4, "Radiohead", "Creep", "Alt Rock", Duration{ 238 },
        "/music/creep.mp3", "mp3", 6ULL * 1024 * 1024));

    std::cout << "Total tracks: " << library.Size() << '\n';
    if (Track* found = library.FindById(2))
    {
        std::cout << "FindById(2): " << found->Describe() << '\n';
    }
    if (const auto* rock = library.FindByGenre("Rock"))
    {
        std::cout << "Genre Rock size: " << rock->size() << '\n';
    }
    std::cout << "Genres:";
    for (const auto& g : library.Genres())
    {
        std::cout << " [" << g << "]";
    }
    std::cout << '\n';

    Separator("2. STL algorithms with lambdas: find_if, count_if, any_of, all_of");
    Track* longTrack = music::FindFirstTrack(library,
        [](const Track& t) { return t.GetDuration().GetSeconds() > 350; });
    if (longTrack != nullptr)
    {
        std::cout << "First track longer than 350s: " << longTrack->Describe() << '\n';
    }

    const auto longCount = music::CountTracks(library,
        [](const Track& t) { return t.GetDuration().GetSeconds() >= 300; });
    std::cout << "Tracks >= 300s: " << longCount << '\n';

    const bool hasGrunge = music::AnyTrack(library,
        [](const Track& t) { return t.GetGenre() == "Grunge"; });
    std::cout << "Any Grunge: " << std::boolalpha << hasGrunge << '\n';

    const bool allHaveFile = music::AllTracks(library,
        [](const Track& t) { return !t.GetAudioFile().GetPath().empty(); });
    std::cout << "All have audio path: " << allHaveFile << '\n';

    Separator("3. Filter, transform, sort with lambdas");
    const auto rockTracks = music::FilterTracks(library,
        [](const Track& t) { return t.GetGenre() == "Rock"; });
    std::cout << "Rock tracks: " << rockTracks.size() << '\n';

    const auto titles = music::CollectTitles(library);
    std::cout << "Titles via std::transform:";
    for (const auto& title : titles)
    {
        std::cout << " [" << title << "]";
    }
    std::cout << '\n';

    const auto sortedByDuration = music::SortedByDuration(library, true);
    std::cout << "Sorted by duration ascending:\n";
    for (const Track* t : sortedByDuration)
    {
        std::cout << "  " << t->GetTitle() << " (" << t->GetDuration() << ")\n";
    }

    Separator("4. std::accumulate: total duration");
    const Duration total = music::TotalDuration(library);
    const Duration available = music::AvailableDuration(library);
    std::cout << "Total duration: " << total << '\n';
    std::cout << "Available duration: " << available << '\n';

    Separator("5. Grouping by genre with std::map");
    const auto groups = music::GroupByGenre(library);
    for (const auto& [genre, items] : groups)
    {
        std::cout << "Genre " << genre << ": " << items.size() << '\n';
    }
    const auto counts = music::GenreCounts(library);
    std::cout << "Genre count entries: " << counts.size() << '\n';

    Separator("6. Capturing lambda and mutation of local state");
    std::size_t blockedCount = 0;
    if (Track* nirvana = library.FindById(3))
    {
        nirvana->Block();
    }
    const auto playable = music::FilterTracks(library,
        [&blockedCount](const Track& t)
        {
            if (!t.IsAvailable())
            {
                ++blockedCount;
                return false;
            }
            return true;
        });
    std::cout << "Playable after blocking one: " << playable.size()
              << ", blocked counted: " << blockedCount << '\n';

    Separator("End of demo");
    return 0;
}