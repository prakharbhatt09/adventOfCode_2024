#include <fstream>
#include <vector>
#include <iostream>
#include <set>

using Grid = std::vector<std::string>;

struct GuardState
{
    int row;
    int col;
    int dir;

    bool operator<(const GuardState& other) const
    {
        if(row != other.row)
        {
            return row < other.row;
        }

        if(col != other.col)
        {
            return col < other.col;
        }

        return dir < other.dir;
    }
};

static const int dr[4] = {-1,0,1,0};
static const int dc[4] = {0,1,0,-1};

Grid fetchGrid(const std::string& file)
{
    std::ifstream inputFile(file);
    if(!inputFile)
    {
        std::cout << "cannot open file" << std::endl;   
        return {};
    }

    Grid grid;

    std::string inputLine;

    while(getline(inputFile, inputLine))
    {
        if(inputLine.empty())
        {
            continue;
        }

        grid.push_back(inputLine);
    }

    return grid;
}

GuardState findGuard(Grid& grid)
{
    auto R = grid.size();
    if(R == 0)
    {
        throw std::runtime_error("no data, row is zero");
    }

    auto C = grid.at(0).size();

    for(int i = 0; i < R; ++i)
    {
        for(int j = 0; j < C; ++j)
        {
            char guardPos = grid[i][j];
            int dir = -1;
            if(guardPos == '^' || guardPos == '<' || guardPos == '>' || guardPos == 'v')
            {
                switch (guardPos)
                {
                    case '^':
                        dir = 0;
                        break;
                    case '>':
                        dir = 1;
                        break;
                    case 'v':
                        dir = 2;
                        break;
                    case '<':
                        dir = 3;
                        break;
                    default:
                        break;
                }

                if(dir >= 0)
                {
                    grid[i][j] = '.';
                    return GuardState{i, j, dir};
                }
            }
        }
    }
    throw std::runtime_error("guard nto found on the map");
}

static bool isInGridBounds(int currentR, int currentC, int totalR, int totalC)
{
    return currentR >= 0 && currentR < totalR && currentC >= 0 && currentC < totalC;
}

std::set<std::pair<int,int>> trackGuardPath(const Grid& grid, const GuardState& startPos)
{
    std::set<std::pair<int,int>> visited;
    auto rx_guard = startPos.row;
    auto cx_guard = startPos.col;
    auto dir = startPos.dir;

    visited.emplace(rx_guard, cx_guard);

    auto R = grid.size();
    auto C = grid.at(0).size();

    while(true)
    {
        int rNext = rx_guard + dr[dir];
        int cNext = cx_guard + dc[dir];
        if(isInGridBounds(rNext, cNext, R, C)  && grid[rNext][cNext] == '#')
        {
            dir = (dir + 1) % 4;
            continue;
        }
        //isInGridBounds(rNext, cNext, R, C)

        rx_guard = rNext;
        cx_guard = cNext;
        if(!isInGridBounds(rx_guard, cx_guard, R, C))
        {
            break;
        }
        visited.emplace(rx_guard, cx_guard);
    }
    return visited;
}

bool placesGuardInLoop(const Grid& grid, const GuardState& startPos)
{
    auto R = grid.size();
    if(R == 0)
    {
        throw std::runtime_error("no data, row is zero");
    }

    auto C = grid.at(0).size();

    std::set<GuardState> seen;
    auto currentPos = startPos;

    while(true)
    {
        if(!isInGridBounds(currentPos.row, currentPos.col, R, C))
        {
            return false;
        }

        auto insertResult = seen.insert(currentPos);
        bool inserted = insertResult.second;
        if(!inserted)
        {
            return true;
        }

        int rNext = currentPos.row + dr[currentPos.dir];
        int cNext = currentPos.col + dc[currentPos.dir];

        if(isInGridBounds(rNext, cNext, R, C)  && grid[rNext][cNext] == '#')
        {
            currentPos.dir = (currentPos.dir + 1) % 4;
            continue;
        }

        currentPos.row = rNext;
        currentPos.col = cNext;
    }
}

int totalValidTilesToPutGuardInLoop(const Grid& grid, const GuardState& startPos)
{
    const auto visitedTiles = trackGuardPath(grid, startPos);
    int tilesCountThatPutsGuardInLoop = 0;

    for(auto& [r,c] : visitedTiles)
    {
        if(r == startPos.row && c == startPos.col)
        {
            continue;
        }

        if(grid[r][c] != '.')
        {
            continue;
        }

        auto modifiedGrid = grid;
        modifiedGrid[r][c] = '#';

        if(placesGuardInLoop(modifiedGrid, startPos))
        {
            ++tilesCountThatPutsGuardInLoop;
        }
    }
    return tilesCountThatPutsGuardInLoop;
}

int main()
{
    auto grid = fetchGrid("day6_input.txt");
    if(grid.empty())
    {
        std::cout << "no input" << std::endl;   
        return 1;
    }

    auto guardPos = findGuard(grid);

    auto visited = trackGuardPath(grid, guardPos);

    std::cout << "total visited tiles by the guard:" << visited.size() << std::endl;

    auto numTilesToPutGuardInLoop = totalValidTilesToPutGuardInLoop(grid, guardPos);

    std::cout << "total tiles to put guard in looop:" << numTilesToPutGuardInLoop << std::endl;

}