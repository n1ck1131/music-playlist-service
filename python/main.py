"""Демонстрация ЛР5 на Python: интерфейс, полиморфизм,
конфигурирование, исключения, Comparable-аналог."""

from music.audio_file import AudioFile
from music.base_entity import BaseEntity
from music.exceptions import (
    DomainError,
    DuplicateTrackError,
    EmptyPlaylistError,
    NotPlayableError,
    TrackLimitExceeded,
)
from music.iplayable import IPlayable
from music.playback_policy import ReversePolicy
from music.playlist import Playlist
from music.track import Track


def issue_play(item: IPlayable, listener: str) -> None:
    """Код через интерфейс: не знает конкретного класса."""
    item.play(listener)


def try_play_from_base(item: BaseEntity, listener: str) -> None:
    """Аналог dynamic_cast: isinstance."""
    if isinstance(item, IPlayable):
        item.play(listener)
    else:
        print(f"  not IPlayable: {item.describe()}")


def sep(title: str) -> None:
    print("\n" + "=" * 60)
    print(title)
    print("=" * 60)


def main() -> None:
    sep("1. Create tracks")
    track1 = Track(1, "Queen", "Bohemian Rhapsody", "Rock", 355,
                   "/music/queen.mp3", "mp3", 8 * 1024 * 1024)
    track2 = Track(2, "Daft Punk", "Get Lucky", "Electronic", 369,
                   "/music/daft_punk.m4a", "m4a", 9 * 1024 * 1024)

    sep("2. Add tracks: success and rule violation")
    playlist = Playlist(100, "My Favorite", "Best of all time")
    try:
        playlist.add_track(track1)
        playlist.add_track(track1)  # дубликат
    except DuplicateTrackError as e:
        print(f"  caught: {e}")
    except DomainError as e:
        print(f"  domain error: {e}")
    playlist.add_track(track2)

    sep("3. Empty playlist publish: exception + finally")
    empty = Playlist(101, "Empty", "Nothing here")
    try:
        empty.publish()
    except EmptyPlaylistError as e:
        print(f"  caught: {e}")
    finally:
        print("  [finally] publish attempt finished")

    sep("4. Publish and play (SequentialPolicy)")
    playlist.publish()
    issue_play(playlist, "Ivanov")

    sep("5. Dynamic configuration: change policy")
    playlist.set_policy(ReversePolicy())
    issue_play(playlist, "Petrov")

    sep("6. Early vs late binding")
    base: BaseEntity = playlist
    print(f"  Early (BaseEntity.get_kind):  {BaseEntity.get_kind()}")
    print(f"  Late  (base.describe):        {base.describe()}")
    print(f"  Direct Playlist.get_kind:     {Playlist.get_kind()}")

    sep("7. isinstance: IPlayable check")
    audio = AudioFile("/music/sample.mp3", "mp3", 1024)
    try_play_from_base(playlist, "Sidorov")
    try_play_from_base(audio, "Kuznetsov")

    sep("8. Blocked track: NotPlayableError")
    track3 = Track(3, "Nirvana", "Teen Spirit", "Grunge", 301,
                   "/music/nirvana.ogg", "ogg", 7 * 1024 * 1024)
    playlist2 = Playlist(102, "Rock Mix", "Old school")
    playlist2.add_track(track3)
    playlist2.publish()
    track3.block()
    try:
        issue_play(playlist2, "Mikhailov")
    except NotPlayableError as e:
        print(f"  caught: {e}")
    except DomainError as e:
        print(f"  domain error: {e}")

    sep("9. Track limit: TrackLimitExceeded")
    strict = Playlist(103, "Strict", "Only two", track_limit=2)
    t4 = Track(4, "A", "Song A", "Pop", 200, "/a.mp3", "mp3", 1024)
    t5 = Track(5, "B", "Song B", "Rock", 210, "/b.mp3", "mp3", 1024)
    t6 = Track(6, "C", "Song C", "Jazz", 220, "/c.mp3", "mp3", 1024)
    strict.add_track(t4)
    strict.add_track(t5)
    try:
        strict.add_track(t6)
    except TrackLimitExceeded as e:
        print(f"  caught: {e}")

    sep("10. Comparable-аналог: sorted() через __lt__")
    p1 = Playlist(201, "Zebra", "z")
    p2 = Playlist(202, "Alpha", "a")
    p3 = Playlist(203, "Middle", "m")
    for p in sorted([p1, p2, p3]):
        print(f"  {p.title}")


if __name__ == "__main__":
    main()