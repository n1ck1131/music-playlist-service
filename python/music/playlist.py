from .base_entity import BaseEntity
from .exceptions import (
    DuplicateTrackError,
    EmptyPlaylistError,
    NotPlayableError,
    TrackBlockedError,
    TrackLimitExceeded,
)
from .iplayable import IPlayable
from .playback_policy import IPlaybackPolicy, SequentialPolicy
from .track import Track


class PlaylistState:
    DRAFT = "draft"
    PUBLISHED = "published"
    BLOCKED = "blocked"


class Playlist(BaseEntity, IPlayable):
    """Плейлист: агрегирует треки, хранит политику воспроизведения.

    Аналог Comparable — через __lt__ (сортировка sorted() работает).
    """

    DEFAULT_TRACK_LIMIT = 50

    def __init__(
        self,
        id: int,
        title: str,
        description: str,
        track_limit: int = DEFAULT_TRACK_LIMIT,
        policy: IPlaybackPolicy | None = None,
    ) -> None:
        self._id = id
        self._title = title
        self._description = description
        self._state = PlaylistState.DRAFT
        self._tracks: list[Track] = []
        self._track_limit = track_limit
        self._policy: IPlaybackPolicy = policy or SequentialPolicy()
        print(f"[Playlist] created: {self._title}")

    # Comparable-аналог
    def __lt__(self, other: "Playlist") -> bool:
        return self._title < other._title

    def __eq__(self, other: object) -> bool:
        if not isinstance(other, Playlist):
            return NotImplemented
        return self._id == other._id

    @staticmethod
    def get_kind() -> str:
        return "плейлист"

    def describe(self) -> str:
        return (f"плейлист «{self._title}»: {self._description}, "
                f"треков: {len(self._tracks)}")

    @property
    def id(self) -> int:
        return self._id

    @property
    def title(self) -> str:
        return self._title

    @property
    def track_count(self) -> int:
        return len(self._tracks)

    def add_track(self, track: Track) -> None:
        if len(self._tracks) >= self._track_limit:
            raise TrackLimitExceeded(self._track_limit)
        if any(t.id == track.id for t in self._tracks):
            raise DuplicateTrackError(track.title)
        if not track.is_available():
            raise TrackBlockedError(track.title)
        self._tracks.append(track)
        print(f"[Playlist] added track: {track.title}")

    def publish(self) -> None:
        if not self._tracks:
            raise EmptyPlaylistError(self._title)
        for t in self._tracks:
            if not t.is_available():
                raise TrackBlockedError(t.title)
        self._state = PlaylistState.PUBLISHED
        print(f"[Playlist] published: {self._title}")

    def set_policy(self, policy: IPlaybackPolicy) -> None:
        self._policy = policy
        print(f"[Playlist] policy changed to: {policy.name()}")

    def is_available(self) -> bool:
        if self._state != PlaylistState.PUBLISHED:
            return False
        return all(t.is_available() for t in self._tracks)

    def play(self, listener: str) -> None:
        if not self.is_available():
            raise NotPlayableError(self._title)
        order = self._policy.build_order(len(self._tracks))
        print(f'Playlist "{self._title}", order: {self._policy.name()}')
        for idx in order:
            self._tracks[idx].play(listener)

    def stop(self) -> None:
        print(f'Playlist "{self._title}" stopped')