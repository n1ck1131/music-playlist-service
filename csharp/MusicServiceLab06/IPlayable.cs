namespace MusicServiceLab06;

public interface IPlayable
{
    void Play(string listener);
    void Stop();
    bool IsAvailable { get; }
}