namespace MusicServiceLab06;

public abstract class BaseEntity
{
    public string GetKind() => "сущность";

    public abstract string Describe();
}