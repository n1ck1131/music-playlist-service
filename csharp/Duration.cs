namespace MusicServiceLab06;

public readonly struct Duration : IEquatable<Duration>, IComparable<Duration>
{
    public long Seconds { get; }

    public Duration(long seconds) => Seconds = seconds;

    public Duration(long minutes, long seconds) : this(minutes * 60 + seconds) { }

    public static Duration operator +(Duration left, Duration right) =>
        new(left.Seconds + right.Seconds);

    public static Duration operator *(Duration duration, long count) =>
        new(duration.Seconds * count);

    public static Duration operator *(long count, Duration duration) =>
        duration * count;

    public static bool operator ==(Duration left, Duration right) =>
        left.Seconds == right.Seconds;

    public static bool operator !=(Duration left, Duration right) =>
        !(left == right);

    public static bool operator <(Duration left, Duration right) =>
        left.Seconds < right.Seconds;

    public static bool operator >(Duration left, Duration right) =>
        left.Seconds > right.Seconds;

    public static bool operator <=(Duration left, Duration right) =>
        left.Seconds <= right.Seconds;

    public static bool operator >=(Duration left, Duration right) =>
        left.Seconds >= right.Seconds;

    public bool Equals(Duration other) => Seconds == other.Seconds;
    public override bool Equals(object? obj) => obj is Duration other && Equals(other);
    public override int GetHashCode() => Seconds.GetHashCode();
    public int CompareTo(Duration other) => Seconds.CompareTo(other.Seconds);

    public override string ToString()
    {
        var minutes = Seconds / 60;
        var seconds = Seconds % 60;
        return $"{minutes} мин {seconds} с";
    }
}