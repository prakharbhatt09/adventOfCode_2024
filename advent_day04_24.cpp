#include <iostream>
#include <fstream>
#include <vector>

int main()
{
    std::ifstream inputFile("day4_input.txt");

    if(!inputFile)
    {
        std::cout << "cannot open file" << std::endl;
    }

    std::vector<std::string>inputDataVec;
    std::string inputLine;
    while(std::getline(inputFile, inputLine))
    {
        inputDataVec.push_back(inputLine);
    }

    inputFile.close();

    size_t rows = inputDataVec.size();
    size_t cols = inputDataVec.at(0).size();

    std::cout << "dataVec has rows:" << rows << std::endl;
    std::cout << "dataVec has cols:" << cols << std::endl;

    const std::string wordToFind {"XMAS"};
    const auto wordToSearchSize {wordToFind.size()};
    const std::vector<std::pair<int, int>> directions{{1,0}, {-1,0}, //left right
                                                      {0,1}, {0,-1}, //up down
                                                      {1,1}, {1,-1}, // right up and down in diag
                                                      {-1,1}, {-1,-1}}; //left up and down in diag

    int totalXMASCount = 0;

    for(auto r=0; r<rows; ++r)
    {
        for(auto c=0; c<cols; ++c)
        {
            if(inputDataVec[r][c] != wordToFind[0])
            {
                continue;
            }

            for(auto &d : directions)
            {
                auto x = d.first;
                auto y = d.second;

                bool match = true;

                for(auto k=0; k<wordToSearchSize; ++k)
                {
                    auto movingRows = r + y*k;
                    auto movingCols = c + x*k;

                    if(movingRows < 0 || movingRows >= rows || movingCols < 0 || movingCols >= cols)
                    {
                        match = false;
                        break;
                    }

                    if(inputDataVec[movingRows][movingCols] != wordToFind[k])
                    {
                        match = false;
                        break;
                    }
                }

                if(match)
                {
                    ++totalXMASCount;
                }
            }
        }
    }
    std::cout << "total count of found XMAS instances in all directions: " << totalXMASCount << std::endl;

    //part 2
    int totalMASCountinXShape = 0;

    for(auto r=1; r<rows-1; ++r)
    {
        for(auto c=1; c<cols-1; ++c)
        {
            if(inputDataVec[r][c] != wordToFind[2])
            {
                continue;
            }

            //top left or bottom right for M and S
            char tl = inputDataVec[r+1][c-1];
            char br = inputDataVec[r-1][c+1];
            //top right or bottom left for M and S
            char tr = inputDataVec[r+1][c+1];
            char bl = inputDataVec[r-1][c-1];

            bool cndn1 = (tl == 'M' && br == 'S') || (tl == 'S' && br == 'M');
            bool cndn2 = (tr == 'M' && bl == 'S') || (tr == 'S' && bl == 'M');

            if(cndn1 && cndn2)
            {
                ++totalMASCountinXShape;
            }            
        }
    }
    std::cout << "total count of found MAS instances in X shape: " << totalMASCountinXShape << std::endl;

}