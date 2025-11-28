#include <vector>
#include <cmath>
#include <iostream>
#include <fstream>
#include <sstream>

bool isReportSafe(std::vector<int>levels)
{
    if(levels.size() < 2)
    {
        return false;
    }

    bool increasing = levels.at(1) > levels.at(0);
    bool decreasing = levels.at(1) < levels.at(0);

    for(auto i = 1; i<levels.size(); ++i)
    {
        auto difference = levels.at(i) - levels.at(i-1);

        if((abs(difference) < 1) || (abs(difference) >3))
        {
            return false;
        }

        if(increasing && (difference < 0))
        {
            return false;
        }

        if(decreasing && (difference > 0))
        {
            return false;
        }

    }
    return true;
}

int main()
{
    //std::vector<int> singleReport{7,6,4,2,1};
    //bool isSafe = isReportSafe(singleReport);
    //std::cout << "is report safe?:" << isSafe;
    std::vector<std::vector<int>> Reports{};

    std::ifstream inputFile("day2_input.txt");
    std::string line;

    while (std::getline(inputFile, line))
    {
        std::stringstream ss(line);
        std::vector<int> report;
        int level;

        while(ss >> level)
        {
            report.push_back(level);
        }

        if(!report.empty())
        {
            Reports.push_back(report);
        }
        else
        {
            std::cout << "unable to process single report" << std::endl;
        }
    }

    inputFile.close();

    if(Reports.empty())
    {
        return 1;
    }

    int totalSafeReports{0};

    for (auto report = 0; report < Reports.size(); ++report)
    {
        if(isReportSafe(Reports.at(report))){
            ++totalSafeReports;
        }
    }

    std::cout << "total no of Safe reports:" << totalSafeReports << std::endl;

    return 0;
}