namespace MusicServiceLab06;

public class Track : BaseEntity, IPlayable, IComparable<Track>
{
    public long Id { get; }
    public string Artist { get; }
    public string Title { get; }
    public string Genre { get; }
    public Duration Duration { get; }
    public AudioFile AudioFile { get; }
    public bool IsBlocked { get; private set; }

    public bool IsAvailable => !IsBlocked;

    public Track(long id, string artist, string title, string genre,
                 Duration duration, AudioFile audioFile)
    {
        Id = id;
        Artist = artist;
        Title = title;
        Genre = genre;
        Duration = duration;
        AudioFile = audioFile;
    }

    public void Play(string listener)
    {
        if (!IsAvailable) throw new TrackBlockedError(Title);
        Console.WriteLine($"  playing: {Artist} - {Title} (listener: {listener})");
    }

    public void Stop() => Console.WriteLine($"  stopped: {Title}");

    public void Block() => IsBlocked = true;

    public override string Describe() => $"трек «{Title}», исполнитель {Artist}";

    public override bool Equals(object? obj) =>
        obj is Track other && Id == other.Id;

    public override int GetHashCode() => Id.GetHashCode();

    public static bool operator ==(Track? left, Track? right) =>
        left is null ? right is null : left.Equals(right);

    public static bool operator !=(Track? left, Track? right) => !(left == right);

    public int CompareTo(Track? other) =>
        other is null ? 1 : Id.CompareTo(other.Id);

    public override string ToString() => Describe();
}