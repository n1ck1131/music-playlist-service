#include "audio_file.hpp"
#include "base_entity.hpp"
#include "exceptions.hpp"
#include "iplayable.hpp"
#include "playback_policy.hpp"
#include "playlist.hpp"
#include "track.hpp"

#include "author.hpp"
#include "listener.hpp"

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

// Функция для ЛР4
void RunLab4Demo()
{
    std::cout << "\n\n---------- LAB 4: inheritance  ----------\n";
    
    auto pl1 = std::make_shared<music::Playlist>(1, "Rock Hits", "Best rock", 10);
    auto pl2 = std::make_shared<music::Playlist>(2, "Chill", "Relax", 10);

    std::vector<std::unique_ptr<music::BaseUser>> users;
    users.push_back(std::make_unique<music::Listener>("Lev", pl1, "Premium"));
    users.push_back(std::make_unique<music::Author>("Bob", pl2, "Rock fan #rock #guitar"));

    std::cout << "\n--- Polymorphism ---\n";
    for (const auto& u : users) {
        std::cout << u->Describe() << "\n";
    }

    std::cout << "\n--- Deep Copy (Clone) ---\n";
    auto clonedListener = users[0]->Clone();
    std::cout << "Original playlist: " << users[0]->GetPlaylist()->GetTitle() << "\n";
    std::cout << "Cloned playlist:   " << clonedListener->GetPlaylist()->GetTitle() << "\n";

    std::cout << "\n--- Virtual Destructor test ---\n";
    {
        std::unique_ptr<music::BaseUser> temp = std::make_unique<music::Listener>("Temp", nullptr, "Free");
        std::cout << "Deleting Listener via BaseUser pointer...\n";
    } // Здесь сработает ~BaseUser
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

    PrintSeparator("6. Rules: duplicate, limit, empty publish");
    auto trackA = std::make_shared<Track>(30, "E", "Song E", "Pop", 220,
                                          "/music/e.mp3", "mp3", 1024);
    auto trackB = std::make_shared<Track>(31, "F", "Song F", "Rock", 230,
                                          "/music/f.mp3", "mp3", 1024);

    auto strict = std::make_shared<Playlist>(101, "Strict", "Only two", 2);
    strict->AddTrack(trackA);
    strict->AddTrack(trackA);      // дубликат — отказ
    strict->AddTrack(trackB);      // второй трек — ок
    auto extra = std::make_shared<Track>(32, "G", "Song G", "Pop", 240,
                                         "/music/g.mp3", "mp3", 1024);
    strict->AddTrack(extra);       // лимит — отказ

    auto empty = std::make_shared<Playlist>(102, "Empty", "Nothing", 5);
    empty->Publish();              // пустой — отказ

    PrintSeparator("7. blocked track: not added, playlist becomes unplayable");
    auto blockable = std::make_shared<Track>(40, "Some", "Blockable", "Pop", 150,
                                             "/music/blockable.mp3", "mp3", 1024);
    auto pub = std::make_shared<Playlist>(103, "Pub", "Published", 5);
    pub->AddTrack(blockable);
    pub->Publish();
    std::cout << "pub playable before block: " << pub->IsPlayable() << '\n';

    blockable->Block();
    std::cout << "blockable playable: " << blockable->IsPlayable() << '\n';
    std::cout << "pub playable after block:  " << pub->IsPlayable() << '\n';

    auto other = std::make_shared<Playlist>(104, "Other", "New", 5);
    other->AddTrack(blockable);    // отказ: трек недоступен

    RunLab4Demo(); // Вызов новой лабы

    PrintSeparator("End of demonstration");

    return 0;
}