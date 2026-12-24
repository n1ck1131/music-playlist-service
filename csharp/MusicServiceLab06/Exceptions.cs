namespace MusicServiceLab06;

public class DomainError : Exception
{
    public DomainError(string message) : base(message) { }
}

public class EmptyPlaylistError : DomainError
{
    public EmptyPlaylistError(string title) : base($"пустой плейлист: {title}") { }
}

public class DuplicateTrackError : DomainError
{
    public DuplicateTrackError(string title) : base($"трек уже есть: {title}") { }
}

public class TrackLimitExceeded : DomainError
{
    public TrackLimitExceeded(int limit) : base($"превышен лимит: {limit}") { }
}

public class TrackBlockedError : DomainError
{
    public TrackBlockedError(string title) : base($"трек недоступен: {title}") { }
}

public class NotPlayableError : DomainError
{
    public NotPlayableError(string title) : base($"нельзя включить: {title}") { }
}