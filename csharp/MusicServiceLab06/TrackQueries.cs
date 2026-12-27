namespace MusicServiceLab06;

public static class TrackQueries
{
    public static Track? FindFirst(TrackLibrary library, Func<Track, bool> predicate) =>
        library.Tracks.FirstOrDefault(predicate);

    public static int CountTracks(TrackLibrary library, Func<Track, bool> predicate) =>
        library.Tracks.Count(predicate);

    public static bool AnyTrack(TrackLibrary library, Func<Track, bool> predicate) =>
        library.Tracks.Any(predicate);

    public static bool AllTracks(TrackLibrary library, Func<Track, bool> predicate) =>
        library.Tracks.All(predicate);

    public static List<Track> FilterTracks(TrackLibrary library, Func<Track, bool> predicate) =>
        library.Tracks.Where(predicate).ToList();

    public static List<string> CollectTitles(TrackLibrary library) =>
        library.Tracks.Select(t => t.Title).ToList();

    public static List<Track> SortedByDuration(TrackLibrary library, bool ascending = true) =>
        ascending
            ? library.Tracks.OrderBy(t => t.Duration.Seconds).ToList()
            : library.Tracks.OrderByDescending(t => t.Duration.Seconds).ToList();
}