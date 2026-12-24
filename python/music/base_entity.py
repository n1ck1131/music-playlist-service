from abc import ABC, abstractmethod


class BaseEntity(ABC):
    """Абстрактная сущность.

    В Python все обычные методы виртуальны (как в Java).
    «Раннее связывание» имитируется явным вызовом от базового класса:
        BaseEntity.get_kind()  ->  "сущность"
    Даже если объект — Playlist.
    """

    @staticmethod
    def get_kind() -> str:
        return "сущность"

    @abstractmethod
    def describe(self) -> str:
        raise NotImplementedError