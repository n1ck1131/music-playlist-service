from abc import ABC, abstractmethod


class IPlayable(ABC):
    """Интерфейс: объект можно включить слушателю.

    Полей нет, только абстрактные методы.
    """

    @abstractmethod
    def play(self, listener: str) -> None:
        raise NotImplementedError

    @abstractmethod
    def stop(self) -> None:
        raise NotImplementedError

    @abstractmethod
    def is_available(self) -> bool:
        raise NotImplementedError