#include "audio_file.hpp"
#include "base_entity.hpp"
#include "exceptions.hpp"
#include "iplayable.hpp"
#include "playback_policy.hpp"
#include "playlist.hpp"
#include "track.hpp"

#include <iostream>

using music::AudioFile;
using music::BaseEntity;
using music::DomainError;
using music::DuplicateTrackError;
using music::EmptyPlaylistError;
using music::IPlayable;
using music::NotPlayableError;
using music::Playlist;
using music::ReversePolicy;
using music::Track;
using music::TrackLimitExceeded;

namespace
{

// Код через интерфейс: не знает конкретного класса.
void IssuePlay(IPlayable& item, std::string_view listener)
{
    item.Play(listener); // Play сам бросает, если недоступно
}

// Аналог dynamic_cast: проверить, реализует ли объект IPlayable.
void TryPlay(BaseEntity& item, std::string_view listener)
{
    if (auto* playable = dynamic_cast<IPlayable*>(&item))
    {
        playable->Play(listener);
    }
    else
    {
        std::cout << "  not IPlayable: " << item.Describe() << '\n';
    }
}

void Separator(const char* title)
{
    std::cout << "\n===== " << title << " =====\n";
}

} // namespace

int main()
{
    Separator("1. Create tracks");
    Track track1{ 1, "Queen", "Bohemian Rhapsody", "Rock", 355,
                  "/music/queen.mp3", "mp3", 8ULL * 1024 * 1024 };
    Track track2{ 2, "Daft Punk", "Get Lucky", "Electronic", 369,
                  "/music/daft_punk.m4a", "m4a", 9ULL * 1024 * 1024 };

    Separator("2. Add tracks: success and rule violation");
    Playlist playlist{ 100, "My Favorite", "Best of all time", 5 };
    try
    {
        playlist.AddTrack(track1);
        playlist.AddTrack(track1); // дубликат
    }
    catch (const DuplicateTrackError& e)
    {
        std::cout << "  caught: " << e.what() << '\n';
    }
    catch (const DomainError& e)
    {
        std::cout << "  domain error: " << e.what() << '\n';
    }
    playlist.AddTrack(track2);

    Separator("3. Empty playlist publish: exception");
    Playlist empty{ 101, "Empty", "Nothing here", 5 };
    try
    {
        empty.Publish();
    }
    catch (const EmptyPlaylistError& e)
    {
        std::cout << "  caught: " << e.what() << '\n';
    }
    catch (const DomainError& e)
    {
        std::cout << "  domain error: " << e.what() << '\n';
    }

    Separator("4. Publish and play (SequentialPolicy)");
    playlist.Publish();
    IssuePlay(playlist, "Ivanov");

    Separator("5. Dynamic configuration: change policy");
    playlist.SetPolicy(std::make_unique<ReversePolicy>());
    IssuePlay(playlist, "Petrov");

    Separator("6. Early vs late binding");
    BaseEntity& base = playlist;
    std::cout << "  Early (base.GetKind):     " << base.GetKind() << '\n';
    std::cout << "  Late  (base.Describe):    " << base.Describe() << '\n';
    std::cout << "  Direct Playlist::GetKind: " << playlist.GetKind() << '\n';

    Separator("7. dynamic_cast: IPlayable check");
    AudioFile audio{ "/music/sample.mp3", "mp3", 1024 };
    TryPlay(playlist, "Sidorov");
    TryPlay(audio, "Lazarev");

    Separator("8. Blocked track: NotPlayableError");
    Track track3{ 3, "Nirvana", "Teen Spirit", "Grunge", 301,
                  "/music/nirvana.ogg", "ogg", 7ULL * 1024 * 1024 };
    Playlist playlist2{ 102, "Rock Mix", "Old school", 5 };
    playlist2.AddTrack(track3);
    playlist2.Publish();
    track3.Block();
    try
    {
        IssuePlay(playlist2, "Mikhailov");
    }
    catch (const NotPlayableError& e)
    {
        std::cout << "  caught: " << e.what() << '\n';
    }
    catch (const DomainError& e)
    {
        std::cout << "  domain error: " << e.what() << '\n';
    }

    Separator("9. Track limit: TrackLimitExceeded");
    Playlist strict{ 103, "Strict", "Only two", 2 };
    Track t4{ 4, "A", "Song A", "Pop", 200, "/a.mp3", "mp3", 1024 };
    Track t5{ 5, "B", "Song B", "Rock", 210, "/b.mp3", "mp3", 1024 };
    Track t6{ 6, "C", "Song C", "Jazz", 220, "/c.mp3", "mp3", 1024 };
    strict.AddTrack(t4);
    strict.AddTrack(t5);
    try
    {
        strict.AddTrack(t6);
    }
    catch (const TrackLimitExceeded& e)
    {
        std::cout << "  caught: " << e.what() << '\n';
    }

    Separator("End of demo");
    return 0;
}