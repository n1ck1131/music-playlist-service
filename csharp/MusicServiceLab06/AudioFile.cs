namespace MusicServiceLab06;

public class AudioFile : BaseEntity
{
    public const long MaxSizeBytes = 20L * 1024 * 1024;
    public static readonly HashSet<string> SupportedFormats = new() { "mp3", "m4a", "ogg" };

    public string Path { get; }
    public string Format { get; }
    public long SizeBytes { get; }

    public AudioFile(string path, string format, long sizeBytes)
    {
        Path = path;
        Format = format;
        SizeBytes = sizeBytes;
    }

    public bool IsSupportedFormat() => SupportedFormats.Contains(Format);
    public bool IsWithinSizeLimit() => SizeBytes <= MaxSizeBytes;
    public override string Describe() => $"аудиофайл {Path} ({Format})";
}