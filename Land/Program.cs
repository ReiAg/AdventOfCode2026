using System.Diagnostics;

Test1();
Test2();

TestSquareCounter1();
TestSquareCounter2();
TestSquareCounter3();
TestSquareCounter4();

Console.WriteLine(
    $"You got this many squares ma guy: {CountTreeSquares(File.ReadAllLines("input.txt"))}"
);
var counter = new SquareCounter();

Console.WriteLine($"You got this many whatever squares: {counter.Count()}");

int CountTreeSquares(Span<string> TreeMap)
{
    int result = 0;
    List<int> trees = [];
    for (int i = 0; i < TreeMap.Length; i++)
    {
        for (int j = 0; j < TreeMap[i].Length; j++)
        {
            if (TreeMap[i][j] == '#')
            {
                trees.Add(j);
            }
        }
        for (int ti = 0; ti < trees.Count; ti++)
        {
            for (int tj = ti + 1; tj < trees.Count; tj++)
            {
                int d = trees[tj] - trees[ti];
                if (d >= TreeMap.Length - i)
                    break;
                if (TreeMap[i + d][trees[ti]] == '#' && TreeMap[i + d][trees[tj]] == '#')
                {
                    result++;
                }
            }
        }
        trees.Clear();
    }

    return result;
}

void Test1()
{
    var s1 = @"

.##..
.##.#
.....
#.##.
..##.
       ".Split('\n').Where(static s => !string.IsNullOrWhiteSpace(s)).ToArray();
    Debug.Assert(CountTreeSquares(s1) == 2);
}

void Test2()
{
    var s1 = @"

.##..
.##.#
.....
#.###
..##.
       ".Split('\n').Where(static s => !string.IsNullOrWhiteSpace(s)).ToArray();
    Debug.Assert(CountTreeSquares(s1) == 3);
}

void Test3()
{
    var s1 = @"

#####
.##.#
#.#..
#.###
..##.
       ".Split('\n').Where(static s => !string.IsNullOrWhiteSpace(s)).ToArray();
    Debug.Assert(CountTreeSquares(s1) == 5);
}

void TestSquareCounter1()
{
    var counter = new SquareCounter("test1.txt");
    Debug.Assert(counter.Count() == 6);
}

void TestSquareCounter2()
{
    var counter = new SquareCounter("test2.txt");
    Debug.Assert(counter.Count() == 6);
}

void TestSquareCounter3()
{
    var counter = new SquareCounter("test3.txt");
    Debug.Assert(counter.Count() == 5);
}

void TestSquareCounter4()
{
    var counter = new SquareCounter("test4.txt");
    Debug.Assert(counter.Count() == 196);
}

class Vector2i
{
    public int X { get; set; }
    public int Y { get; set; }

    /// <summary>
    /// Squared distance to vector b
    /// </summary>
    public long DistanceTo2(Vector2i b)
    {
        var axbx = b.X - X;
        var ayby = b.Y - Y;
        return (axbx * axbx) + (ayby * ayby);
    }
}

static class VertexExtensions
{
    public static Vector2i[] ConvertStringArrayToVertexList(this string[] stringArr)
    {
        List<Vector2i> vList = [];
        for (int i = 0; i < stringArr.Length; i++)
        {
            for (int j = 0; j < stringArr[i].Length; j++)
            {
                if (stringArr[i][j] == '#')
                    vList.Add(new Vector2i { X = j, Y = i });
            }
        }
        return [.. vList];
    }
}

class SquareCounter(string InputFilePath = "input.txt")
{
    private readonly Vector2i[] Points = File.ReadAllLines(InputFilePath)
        .ConvertStringArrayToVertexList();

    public int Count()
    {
        int squareCount = 0;
        Parallel.For(
            0,
            Points.Length,
            a =>
            {
                for (int b = a + 1; b < Points.Length; b++)
                {
                    for (int c = b + 1; c < Points.Length; c++)
                    {
                        for (int d = c + 1; d < Points.Length; d++)
                        {
                            if (IsSquare(Points[a], Points[b], Points[c], Points[d]))
                            {
                                Interlocked.Increment(ref squareCount);
                            }
                        }
                    }
                }
            }
        );
        // for (int a = 0; a < Points.Length; a++)
        // {
        // }
        return squareCount;
    }

    public bool IsSquare(Vector2i A, Vector2i B, Vector2i C, Vector2i D)
    {
        (A, B, C, D) = Reshufle(A, B, C, D);
        var abd = A.DistanceTo2(B);
        var add = A.DistanceTo2(D);
        var bcd = B.DistanceTo2(C);
        var cdd = C.DistanceTo2(D);

        var acd = A.DistanceTo2(C);
        var bdd = B.DistanceTo2(D);

        return abd == add && abd == bcd && abd == cdd && acd == bdd;
    }

    private (Vector2i, Vector2i, Vector2i, Vector2i) Reshufle(
        Vector2i A,
        Vector2i B,
        Vector2i C,
        Vector2i D
    )
    {
        var abd = A.DistanceTo2(B);
        var acd = A.DistanceTo2(C);
        if (acd > abd)
        {
            return (A, B, C, D);
        }
        return abd == acd ? (A, B, D, C) : (A, C, B, D);
    }
}
