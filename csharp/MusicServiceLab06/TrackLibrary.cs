namespace MusicServiceLab06;

public class TrackLibrary
{
    private readonly List<Track> _tracks = new();
    private readonly Dictionary<long, Track> _byId = new();
    private readonly Dictionary<string, List<Track>> _byGenre = new();

    public IReadOnlyList<Track> Tracks => _tracks;
    public int Size => _tracks.Count;
    public bool Empty => _tracks.Count == 0;

    public void Add(Track track)
    {
        _tracks.Add(track);
        _byId[track.Id] = track;
        if (!_byGenre.TryGetValue(track.Genre, out var list))
        {
            list = new List<Track>();
            _byGenre[track.Genre] = list;
        }
        list.Add(track);
    }

    public Track? FindById(long id) =>
        _byId.TryGetValue(id, out var track) ? track : null;

    public IReadOnlyList<Track>? FindByGenre(string genre) =>
        _byGenre.TryGetValue(genre, out var list) ? list : null;

    public IEnumerable<string> Genres => _byGenre.Keys.OrderBy(g => g);
}