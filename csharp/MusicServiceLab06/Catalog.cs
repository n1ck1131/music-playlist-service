namespace MusicServiceLab06;

public class Catalog<T> where T : IPlayable
{
    private readonly string _name;
    private readonly List<T> _items = new();

    public Catalog(string name) => _name = name;

    public void Add(T item) => _items.Add(item);

    public int Size => _items.Count;

    public T this[int index] => _items[index];

    public int CountAvailable()
    {
        int count = 0;
        foreach (var item in _items)
        {
            if (item.IsAvailable) count++;
        }
        return count;
    }

    public List<T> ReleaseAll()
    {
        var copy = new List<T>(_items);
        _items.Clear();
        return copy;
    }

    // Обобщённый метод со своим параметром U, наследником T
    public void TakeAll<U>(Catalog<U> other) where U : T
    {
        foreach (var item in other.ReleaseAll())
        {
            _items.Add(item);
        }
    }

    public string Name => _name;
}