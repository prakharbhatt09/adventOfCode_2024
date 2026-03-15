#include <vector>
#include <string>
#include <sstream>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <numeric>

struct Point
{
    int rowP;
    int colP;

    bool operator<(const Point& other) const
    {
        if(rowP != other.rowP)
        {
            return rowP < other.rowP;
        }
        return colP < other.colP;
    }
};

class Grid
{
    public:
    Grid(std::vector<std::string> rows) : rows_(std::move(rows)), row(rows_.size()), col(row > 0 ? rows_[0].size() : 0)
    {}

    int rowCount() const
    {
        return row;
    }

    int colCount() const
    {
        return col;
    }

    char at(const Point& p) const
    {
        return rows_[p.rowP][p.colP];
    }

    bool isInside(const Point& p) const
    {
        return p.rowP >= 0 && p.rowP < row && p.colP >= 0 && p.colP < col;
    }

    private:
    std::vector<std::string> rows_;
    int row{0};
    int col{0};
};

std::vector<std::string> fetchLines(const std::string& file)
{
    std::ifstream inputFile(file);
    if(!inputFile)
    {
        std::cout << "cannot open file" << std::endl;   
        return {};
    }

    std::vector<std::string> lines;
    std::string line;

    while(std::getline(inputFile, line))
    {
        if(line.empty())
        {
            continue;
        }
        else
        {
            lines.push_back(line);
        }
    }
    return lines;
}

std::map<char, std::vector<Point>> gatherAntennasByFrequency(const Grid& grid)
{
    std::map<char, std::vector<Point>> antennas;

    for(int r = 0; r < grid.rowCount(); ++r)
    {
        for(int c = 0; c < grid.colCount(); ++c)
        {
            const Point p{r, c};
            const auto cellVal = grid.at(p);
            if(cellVal != '.')
            {
                antennas[cellVal].push_back(p);
            }
        }
    }
    return antennas;
}

Point multiplyByTwo(const Point& p)
{
    return Point{2 * p.rowP, 2 * p.colP};
}

Point subtract(const Point& p1, const Point& p2)
{
    return Point{p1.rowP - p2.rowP, p1.colP - p2.colP};
}

Point add(const Point& p1, const Point& p2)
{
    return Point{p1.rowP + p2.rowP, p1.colP + p2.colP};
}

std::set<Point> antinodesPerPair(const Grid& grid, const Point& p, const Point& q)
{
    std::set<Point> result;
    const auto antinode1 = subtract(multiplyByTwo(p), q);
    const auto antinode2 = subtract(multiplyByTwo(q), p);

    if(grid.isInside(antinode1))
    {
        result.insert(antinode1);
    }

    if(grid.isInside(antinode2))
    {
        result.insert(antinode2);
    }
    return result;
}

std::set<Point> computeAntinodes(const Grid& grid)
{
    const auto antennas = gatherAntennasByFrequency(grid);
    std::set<Point> antinodes;
    for(const auto& antenna : antennas)
    {
        const auto& antennaPositions = antenna.second;
        auto antennaCount = (int)antennaPositions.size();

        for(auto i = 0; i < antennaCount; ++i)
        {
            for(auto j = i + 1; j < antennaCount; ++j)
            {
                antinodes.merge(antinodesPerPair(grid, antennaPositions[i], antennaPositions[j]));
            }
        }
    }
    return antinodes;
}

Point normalizedStep(const Point& from, const Point& to)
{
    const int dr = to.rowP - from.rowP;
    const int dc = to.colP - from.colP;

    const int g = std::gcd(std::abs(dr), std::abs(dc)); // g > 0 because from != to
    return Point{dr / g, dc / g};
}

void addAntinodesForPairPart2(const Grid& grid,
                              const Point& p,
                              const Point& q,
                              std::set<Point>& antinodes)
{
    const Point step = normalizedStep(p, q);

    // Walk forward starting at p (includes p)
    Point cur = p;
    while (grid.isInside(cur))
    {
        antinodes.insert(cur);
        cur = add(cur, step);
    }

    // Walk backward starting one step before p (to avoid inserting p twice)
    cur = subtract(p, step);
    while (grid.isInside(cur))
    {
        antinodes.insert(cur);
        cur = subtract(cur, step);
    }
}

std::set<Point> computeAntinodesPart2(const Grid& grid)
{
    const auto antennas = gatherAntennasByFrequency(grid);
    std::set<Point> antinodes;

    for (const auto& antenna : antennas)
    {
        const auto& positions = antenna.second;
        const int count = static_cast<int>(positions.size());

        // If only one antenna of this frequency, it produces no antinodes in part 2
        if (count < 2)
        {
            continue;
        }

        for (int i = 0; i < count; ++i)
        {
            for (int j = i + 1; j < count; ++j)
            {
                addAntinodesForPairPart2(grid, positions[i], positions[j], antinodes);
            }
        }
    }

    return antinodes;
}

int main()
{
    const auto inputLines = fetchLines("day8_input.txt");

    const Grid grid(inputLines);

    const auto antinodes = computeAntinodes(grid);
    std::cout << "total possible antinodes are: " << antinodes.size() << "\n";

    const auto antinodes2 = computeAntinodesPart2(grid);
    std::cout << "total possible part 2 antinodes: " << antinodes2.size() << "\n";
    
    return 0;
}