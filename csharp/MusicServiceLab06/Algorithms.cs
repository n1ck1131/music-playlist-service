using System.Numerics;

namespace MusicServiceLab06;

public static class Algorithms
{
    // Аналог шаблонной функции Percent из C++
    public static double Percent<T>(T part, T whole) where T : INumber<T>
    {
        if (T.IsZero(whole))
        {
            throw new ArgumentException("Percent: whole == 0");
        }
        return 100.0 * double.CreateChecked(part) / double.CreateChecked(whole);
    }
}