namespace MusicServiceLab06;

public interface IPlaybackPolicy
{
    int[] BuildOrder(int count);
    string Name();
}

public sealed class SequentialPolicy : IPlaybackPolicy
{
    public int[] BuildOrder(int count) => Enumerable.Range(0, count).ToArray();
    public string Name() => "последовательно";
}

public sealed class ReversePolicy : IPlaybackPolicy
{
    public int[] BuildOrder(int count) => Enumerable.Range(0, count).Reverse().ToArray();
    public string Name() => "в обратном порядке";
}