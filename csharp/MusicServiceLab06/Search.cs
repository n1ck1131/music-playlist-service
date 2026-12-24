namespace MusicServiceLab06;

public static class Search
{
    // Перегрузка методов: одна и та же функция, разные параметры.

    public static Track? FindTrack(IReadOnlyList<Track> tracks, string title)
    {
        foreach (var t in tracks)
        {
            if (t.Title == title) return t;
        }
        return null;
    }

    public static Track? FindTrack(IReadOnlyList<Track> tracks, long id)
    {
        foreach (var t in tracks)
        {
            if (t.Id == id) return t;
        }
        return null;
    }
}