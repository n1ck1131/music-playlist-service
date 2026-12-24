namespace MusicServiceLab06;

public enum PlaylistState { Draft, Published, Blocked }

public class Playlist : BaseEntity, IPlayable, IComparable<Playlist>
{
    public const int DefaultTrackLimit = 50;

    public long Id { get; }
    public string Title { get; }
    public string Description { get; }
    public PlaylistState State { get; private set; } = PlaylistState.Draft;

    private readonly List<Track> _tracks = new();
    private readonly int _trackLimit;
    private IPlaybackPolicy _policy;

    public Playlist(long id, string title, string description,
                    int trackLimit = DefaultTrackLimit,
                    IPlaybackPolicy? policy = null)
    {
        Id = id;
        Title = title;
        Description = description;
        _trackLimit = trackLimit;
        _policy = policy ?? new SequentialPolicy();
    }

    public int TrackCount => _tracks.Count;

    public void AddTrack(Track track)
    {
        if (_tracks.Count >= _trackLimit) throw new TrackLimitExceeded(_trackLimit);
        if (_tracks.Any(t => t.Id == track.Id)) throw new DuplicateTrackError(track.Title);
        if (!track.IsAvailable) throw new TrackBlockedError(track.Title);
        _tracks.Add(track);
        Console.WriteLine($"[Playlist] added track: {track.Title}");
    }

    public void Publish()
    {
        if (_tracks.Count == 0) throw new EmptyPlaylistError(Title);
        foreach (var t in _tracks)
        {
            if (!t.IsAvailable) throw new TrackBlockedError(t.Title);
        }
        State = PlaylistState.Published;
        Console.WriteLine($"[Playlist] published: {Title}");
    }

    public void SetPolicy(IPlaybackPolicy policy)
    {
        _policy = policy;
        Console.WriteLine($"[Playlist] policy changed to: {policy.Name()}");
    }

    public bool IsAvailable =>
        State == PlaylistState.Published && _tracks.All(t => t.IsAvailable);

    public void Play(string listener)
    {
        if (!IsAvailable) throw new NotPlayableError(Title);
        Console.WriteLine($"Playlist \"{Title}\", order: {_policy.Name()}");
        foreach (var idx in _policy.BuildOrder(_tracks.Count))
        {
            _tracks[idx].Play(listener);
        }
    }

    public void Stop() => Console.WriteLine($"Playlist \"{Title}\" stopped");

    public override string Describe() =>
        $"плейлист «{Title}»: {Description}, треков: {_tracks.Count}";

    public override bool Equals(object? obj) =>
        obj is Playlist other && Id == other.Id;

    public override int GetHashCode() => Id.GetHashCode();

    public static bool operator ==(Playlist? left, Playlist? right) =>
        left is null ? right is null : left.Equals(right);

    public static bool operator !=(Playlist? left, Playlist? right) => !(left == right);

    public int CompareTo(Playlist? other) =>
        other is null ? 1 : string.CompareOrdinal(Title, other.Title);

    public override string ToString() => Describe();

    // internal — ближайший аналог friend в C#:
    // доступно в пределах этой сборки, но не из других сборок.
    internal string InternalBanner() => $"[internal] {Title}";
}