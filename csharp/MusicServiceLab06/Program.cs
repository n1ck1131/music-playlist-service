using MusicServiceLab06;

namespace MusicServiceLab06;

internal static class Program
{
    private static void Separator(string title)
    {
        Console.WriteLine();
        Console.WriteLine("=" + new string('=', 59));
        Console.WriteLine(title);
        Console.WriteLine("=" + new string('=', 59));
    }

    private static void Main()
    {
        Separator("1. TrackLibrary: List, Dictionary indexes");
        var library = new TrackLibrary();
        library.Add(new Track(1, "Queen", "Bohemian Rhapsody", "Rock", new Duration(355),
            new AudioFile("/music/queen.mp3", "mp3", 8L * 1024 * 1024)));
        library.Add(new Track(2, "Daft Punk", "Get Lucky", "Electronic", new Duration(369),
            new AudioFile("/music/daft_punk.m4a", "m4a", 9L * 1024 * 1024)));
        library.Add(new Track(3, "Nirvana", "Teen Spirit", "Grunge", new Duration(301),
            new AudioFile("/music/nirvana.ogg", "ogg", 7L * 1024 * 1024)));
        library.Add(new Track(4, "Radiohead", "Creep", "Alt Rock", new Duration(238),
            new AudioFile("/music/creep.mp3", "mp3", 6L * 1024 * 1024)));

        Console.WriteLine($"Total tracks: {library.Size}");
        var foundById = library.FindById(2);
        Console.WriteLine($"FindById(2): {foundById?.Describe() ?? "<not found>"}");
        var rock = library.FindByGenre("Rock");
        Console.WriteLine($"Genre Rock size: {rock?.Count ?? 0}");
        Console.WriteLine("Genres: " + string.Join(", ", library.Genres));

        Separator("2. LINQ with lambdas: Where, Any, All, Count");
        var longTrack = TrackQueries.FindFirst(library, t => t.Duration.Seconds > 350);
        Console.WriteLine($"First track > 350s: {longTrack?.Describe() ?? "<not found>"}");
        var longCount = TrackQueries.CountTracks(library, t => t.Duration.Seconds >= 300);
        Console.WriteLine($"Tracks >= 300s: {longCount}");
        Console.WriteLine($"Any Grunge: {TrackQueries.AnyTrack(library, t => t.Genre == "Grunge")}");
        Console.WriteLine($"All have audio path: {TrackQueries.AllTracks(library, t => !string.IsNullOrEmpty(t.AudioFile.Path))}");

        Separator("3. Filter, Select, OrderBy");
        var rockTracks = TrackQueries.FilterTracks(library, t => t.Genre == "Rock");
        Console.WriteLine($"Rock tracks: {rockTracks.Count}");
        Console.WriteLine("Titles: " + string.Join(" | ", TrackQueries.CollectTitles(library)));
        Console.WriteLine("Sorted by duration ascending:");
        foreach (var t in TrackQueries.SortedByDuration(library, true))
        {
            Console.WriteLine($"  {t.Title} ({t.Duration})");
        }

        Separator("4. Aggregation: Sum, Average, GroupBy");
        Console.WriteLine($"Total duration: {PlaylistAnalytics.TotalDuration(library)}");
        Console.WriteLine($"Available duration: {PlaylistAnalytics.AvailableDuration(library)}");
        Console.WriteLine($"Average duration (sec): {PlaylistAnalytics.AverageDurationSeconds(library):F1}");
        foreach (var pair in PlaylistAnalytics.GroupByGenre(library))
        {
            Console.WriteLine($"Genre {pair.Key}: {pair.Value.Count}");
        }

        Separator("5. Capturing local variable in lambda");
        int blockedCount = 0;
        var nirvana = library.FindById(3);
        nirvana?.Block();
        var playable = library.Tracks.Where(t =>
        {
            if (!t.IsAvailable)
            {
                blockedCount++;
                return false;
            }
            return true;
        }).ToList();
        Console.WriteLine($"Playable after blocking one: {playable.Count}, blocked counted: {blockedCount}");

        Separator("End of demo");
    }
}