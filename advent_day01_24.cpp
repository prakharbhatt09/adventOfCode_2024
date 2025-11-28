//advent day 1/24
#include <vector>
#include <iostream>
#include <algorithm>
#include <fstream>
#include <sstream>

long int calculateSantasDistance(std::vector<int>unsortedListA, std::vector<int>unsortedListB)
{
    std::vector<int> listA = unsortedListA;
    std::vector<int> listB = unsortedListB;
    
    std::sort(listA.begin(), listA.end());
    std::sort(listB.begin(), listB.end());
    
    if(listA.size() != listB.size())
    {
        return 1;
    }

    long int distance = 0;
    for(int i=0; i<listA.size(); ++i)
    {
        int myDistCalc = std::abs(listA.at(i) - listB.at(i));
        distance += myDistCalc;
    }
    return distance;
}

int main()
{
    std::vector<int> listA;
    std::vector<int> listB;

    std::ifstream inputFile("day1_input.txt");

    std::string line;
    while (std::getline(inputFile, line))
    {
        std::stringstream ss(line);
        int valueA, valueB;

        if (ss >> valueA >> valueB)
        {
            listA.push_back(valueA);
            listB.push_back(valueB);
        }
        else
        {
            std::cout << "incorrect line " << line << std::endl;
        }
    }

    inputFile.close();

    if (listA.empty() || listB.empty()) {
        std::cout << "no data in input lists" << std::endl;
        return 1;
    }
    //std::vector<int> listA = {3,4,2,1,3,3};
    //std::vector<int> listB = {4,3,5,3,9,3};
    
    auto location = calculateSantasDistance(listA, listB);
    std::cout << "distance is:" <<  location << "\n";

    return 0;
}