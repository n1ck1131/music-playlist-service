from .audio_file import AudioFile
from .base_entity import BaseEntity
from .exceptions import TrackBlockedError
from .iplayable import IPlayable


class TrackState:
    AVAILABLE = "available"
    BLOCKED = "blocked"
    DELETED = "deleted"


class Track(BaseEntity, IPlayable):
    """Трек: BaseEntity + IPlayable. Аудиофайл — композиция."""

    def __init__(
        self,
        id: int,
        artist: str,
        title: str,
        genre: str,
        duration_sec: int,
        file_path: str,
        file_format: str,
        file_size_bytes: int,
    ) -> None:
        self._id = id
        self._artist = artist
        self._title = title
        self._genre = genre
        self._duration_sec = duration_sec
        self._state = TrackState.AVAILABLE
        self._audio_file = AudioFile(file_path, file_format, file_size_bytes)
        print(f"[Track] created: {self._artist} - {self._title}")

    @staticmethod
    def get_kind() -> str:
        return "трек"

    def describe(self) -> str:
        return f"трек «{self._title}», исполнитель {self._artist}"

    @property
    def id(self) -> int:
        return self._id

    @property
    def title(self) -> str:
        return self._title

    @property
    def audio_file(self) -> AudioFile:
        return self._audio_file

    def is_available(self) -> bool:
        return self._state == TrackState.AVAILABLE

    def play(self, listener: str) -> None:
        if not self.is_available():
            raise TrackBlockedError(self._title)
        print(f"  playing: {self._artist} - {self._title} "
              f"(listener: {listener})")

    def stop(self) -> None:
        print(f"  stopped: {self._title}")

    def block(self) -> None:
        self._state = TrackState.BLOCKED
        print(f"[Track] blocked: {self._title}")