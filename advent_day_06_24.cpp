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
};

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

        if(inputLine.back() == '\n')
        {
            inputLine.pop_back();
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

std::set<std::pair<int,int>> trackGuardPath(const Grid& grid, const GuardState& startPos)
{
    std::set<std::pair<int,int>> visited;
    auto rx_guard = startPos.row;
    auto cx_guard = startPos.col;
    auto dir = startPos.dir;

    visited.emplace(rx_guard, cx_guard);

    auto R = grid.size();
    auto C = grid.at(0).size();
    int dr[4] = {-1,0,1,0};
    int dc[4] = {0,1,0,-1};

    while(true)
    {
        int rStep = rx_guard + dr[dir];
        int cStep = cx_guard + dc[dir];
        if(rStep >= 0 && rStep < R && cStep >= 0 && cStep < C && grid[rStep][cStep] == '#')
        {
            dir = (dir + 1) % 4;
            continue;
        }

        rx_guard = rStep;
        cx_guard = cStep;
        if(rx_guard < 0 || rx_guard >= R || cx_guard < 0 || cx_guard >= C)
        {
            break;
        }
        visited.emplace(rx_guard, cx_guard);
    }
}

int main()
{
    std::ifstream inputFile("day6_input.txt");
    if(!inputFile)
    {
        std::cout << "cannot open file" << std::endl;   
    }

    std::vector<std::string> grid;

    std::string inputLine;

    while(getline(inputFile, inputLine))
    {
        if(inputLine.empty())
        {
            continue;
        }

        if(inputLine.back() == '\n')
        {
            inputLine.pop_back();
        }

        grid.push_back(inputLine);
    }

    for(auto &line : grid)
    {
        std::cout << "line:" << line << std::endl;
    }

    auto R = grid.size();
    auto C = grid.at(0).size();

    if(R == 0)
    {
        std::cout << "no data, row is zero" << std::endl;
    }

    int rx_guard = -1, cx_guard = -1, dir = -1;
    bool foundGuard = false;

    for(int i = 0; i < R; ++i)
    {
        for(int j = 0; j < C; ++j)
        {
            char guardPos = grid[i][j];
            if(guardPos == '^' || guardPos == '<' || guardPos == '>' || guardPos == 'v')
            {
                rx_guard = i;
                cx_guard = j;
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

                grid[i][j] = '.';
                foundGuard = true;
                break;
            }
        }
        if(foundGuard)
        {
            break;
        }
    }
    if(dir < 0)
    {
        std::cout << "guard position not found or doesnt exist on map" << std::endl;
        return 1;
    }

    int dr[4] = {-1,0,1,0};
    int dc[4] = {0,1,0,-1};

    std::set<std::pair<int,int>> visited;
    visited.emplace(rx_guard, cx_guard);

    while(true)
    {
        int rStep = rx_guard + dr[dir];
        int cStep = cx_guard + dc[dir];
        if(rStep >= 0 && rStep < R && cStep >= 0 && cStep < C && grid[rStep][cStep] == '#')
        {
            dir = (dir + 1) % 4;
            continue;
        }

        rx_guard = rStep;
        cx_guard = cStep;
        if(rx_guard < 0 || rx_guard >= R || cx_guard < 0 || cx_guard >= C)
        {
            break;
        }
        visited.emplace(rx_guard, cx_guard);
    }

    std::cout << "total visited tiles by the guard:" << visited.size() << std::endl;

}