namespace MusicServiceLab06;

public static class PlaylistAnalytics
{
    public static Duration TotalDuration(TrackLibrary library) =>
        new(library.Tracks.Sum(t => t.Duration.Seconds));

    public static Duration AvailableDuration(TrackLibrary library) =>
        new(library.Tracks.Where(t => t.IsAvailable).Sum(t => t.Duration.Seconds));

    public static Dictionary<string, List<Track>> GroupByGenre(TrackLibrary library) =>
        library.Tracks
            .GroupBy(t => t.Genre)
            .ToDictionary(g => g.Key, g => g.ToList());

    public static Dictionary<string, int> GenreCounts(TrackLibrary library) =>
        library.Tracks
            .GroupBy(t => t.Genre)
            .ToDictionary(g => g.Key, g => g.Count());

    public static double AverageDurationSeconds(TrackLibrary library) =>
        library.Tracks.Count == 0 ? 0 : library.Tracks.Average(t => (double)t.Duration.Seconds);
}