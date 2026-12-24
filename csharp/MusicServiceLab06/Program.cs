using MusicServiceLab06;

static void Sep(string title)
{
    Console.WriteLine();
    Console.WriteLine("=" + new string('=', 59));
    Console.WriteLine(title);
    Console.WriteLine("=" + new string('=', 59));
}

Sep("1. Duration: operators +, *, ==, <, ToString");
var d1 = new Duration(3, 30);
var d2 = new Duration(210);
var total = d1 + d2 + new Duration(0, 30);
Console.WriteLine($"d1 = {d1}");
Console.WriteLine($"d2 = {d2}");
Console.WriteLine($"d1 + d2 + 30s = {total}");
Console.WriteLine($"d1 * 2 = {d1 * 2}");
Console.WriteLine($"2 * d1 = {2 * d1}");
Console.WriteLine($"d1 == d2: {d1 == d2}");
Console.WriteLine($"d1 < new Duration(300): {d1 < new Duration(300)}");

Sep("2. Track and Playlist: ==, !=, Equals, GetHashCode, ToString");
var track1 = new Track(1, "Queen", "Bohemian Rhapsody", "Rock", 355,
    new AudioFile("/music/queen.mp3", "mp3", 8L * 1024 * 1024));
var track2 = new Track(2, "Daft Punk", "Get Lucky", "Electronic", 369,
    new AudioFile("/music/daft_punk.m4a", "m4a", 9L * 1024 * 1024));
var track1Copy = new Track(1, "Queen", "Bohemian Rhapsody", "Rock", 355,
    new AudioFile("/music/queen2.mp3", "mp3", 8L * 1024 * 1024));

Console.WriteLine($"track1 == track1Copy: {track1 == track1Copy}");
Console.WriteLine($"track1 != track2: {track1 != track2}");
Console.WriteLine($"track1.Equals(track1Copy): {track1.Equals(track1Copy)}");
Console.WriteLine($"track1.ToString(): {track1}");

var playlist1 = new Playlist(100, "My Favorite", "Best of all time");
var playlist2 = new Playlist(100, "Copy", "Same id");
Console.WriteLine($"playlist1 == playlist2: {playlist1 == playlist2}");
Console.WriteLine($"playlist1: {playlist1}");

Sep("3. Overloaded FindTrack: by title and by id");
var allTracks = new List<Track> { track1, track2 };
var foundByTitle = Search.FindTrack(allTracks, "Get Lucky");
Console.WriteLine($"by title: {foundByTitle?.Describe() ?? "<not found>"}");
var foundById = Search.FindTrack(allTracks, 1L);
Console.WriteLine($"by id:    {foundById?.Describe() ?? "<not found>"}");

Sep("4. Generic Percent with INumber<T>");
var published = 2;
var totalPlaylists = 5;
Console.WriteLine($"published share: {Algorithms.Percent(published, totalPlaylists)}%");
Console.WriteLine($"float share: {Algorithms.Percent(1.5, 6.0)}%");
// Недопустимый тип — закомментировано для отчёта:
// Algorithms.Percent("3", "12"); // ошибка: string не реализует INumber<string>

Sep("5. Catalog<T> with T : IPlayable");
var trackCatalog = new Catalog<Track>("All tracks");
trackCatalog.Add(new Track(3, "Nirvana", "Teen Spirit", "Grunge", 301,
    new AudioFile("/music/nirvana.ogg", "ogg", 7L * 1024 * 1024)));
trackCatalog.Add(new Track(4, "Radiohead", "Creep", "Alt Rock", 238,
    new AudioFile("/music/creep.mp3", "mp3", 6L * 1024 * 1024)));
Console.WriteLine($"trackCatalog size: {trackCatalog.Size}");
Console.WriteLine($"trackCatalog[0]: {trackCatalog[0]}");

var mainCatalog = new Catalog<IPlayable>("Main");
mainCatalog.TakeAll(trackCatalog); // U = Track, T = IPlayable
Console.WriteLine($"after TakeAll: main={mainCatalog.Size}, trackCatalog={trackCatalog.Size}");

var playlistCatalog = new Catalog<Playlist>("Playlists");
playlistCatalog.Add(new Playlist(200, "Rock", "Rock classics"));
mainCatalog.TakeAll(playlistCatalog); // U = Playlist, T = IPlayable
Console.WriteLine($"after second TakeAll: main={mainCatalog.Size}");

Sep("6. internal as the closest analog of friend");
Console.WriteLine(playlist1.InternalBanner());

Sep("End of demo");