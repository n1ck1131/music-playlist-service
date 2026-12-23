class DomainError(RuntimeError):
    """Базовое исключение предметной области (непроверяемое)."""


class EmptyPlaylistError(DomainError):
    def __init__(self, title: str) -> None:
        super().__init__(f"пустой плейлист: {title}")


class DuplicateTrackError(DomainError):
    def __init__(self, title: str) -> None:
        super().__init__(f"трек уже есть: {title}")


class TrackLimitExceeded(DomainError):
    def __init__(self, limit: int) -> None:
        super().__init__(f"превышен лимит: {limit}")


class TrackBlockedError(DomainError):
    def __init__(self, title: str) -> None:
        super().__init__(f"трек недоступен: {title}")


class NotPlayableError(DomainError):
    def __init__(self, title: str) -> None:
        super().__init__(f"нельзя включить: {title}")