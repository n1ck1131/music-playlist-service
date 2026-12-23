from .base_entity import BaseEntity


class AudioFile(BaseEntity):
    """Аудиофайл. Наследует BaseEntity, но НЕ реализует IPlayable —
    для демонстрации isinstance() в main."""

    MAX_SIZE_BYTES = 20 * 1024 * 1024
    SUPPORTED_FORMATS = {"mp3", "m4a", "ogg"}

    def __init__(self, path: str, fmt: str, size_bytes: int) -> None:
        self._path = path
        self._format = fmt
        self._size_bytes = size_bytes
        print(f"[AudioFile] created: {self._path}")

    @staticmethod
    def get_kind() -> str:
        return "аудиофайл"

    def describe(self) -> str:
        return f"аудиофайл {self._path} ({self._format})"

    @property
    def path(self) -> str:
        return self._path

    @property
    def format(self) -> str:
        return self._format

    @property
    def size_bytes(self) -> int:
        return self._size_bytes

    def is_supported_format(self) -> bool:
        return self._format in self.SUPPORTED_FORMATS

    def is_within_size_limit(self) -> bool:
        return self._size_bytes <= self.MAX_SIZE_BYTES