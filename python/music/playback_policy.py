from abc import ABC, abstractmethod


class IPlaybackPolicy(ABC):
    """Объект поведения: порядок воспроизведения треков."""

    @abstractmethod
    def build_order(self, count: int) -> list[int]:
        raise NotImplementedError

    @abstractmethod
    def name(self) -> str:
        raise NotImplementedError


class SequentialPolicy(IPlaybackPolicy):
    def build_order(self, count: int) -> list[int]:
        return list(range(count))

    def name(self) -> str:
        return "последовательно"


class ReversePolicy(IPlaybackPolicy):
    def build_order(self, count: int) -> list[int]:
        return list(range(count - 1, -1, -1))

    def name(self) -> str:
        return "в обратном порядке"