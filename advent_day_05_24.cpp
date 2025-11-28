#include <iostream>
#include <fstream>
#include <vector>
#include <unordered_map>
#include <queue>

struct Data
{
    std::unordered_map<int, std::vector<int>> rules;
    std::vector<std::vector<int>> updates;
};

Data getRulesAndUpdates(std::ifstream &inputFile)
{
    Data result;
    std::string inputLine;

    while(std::getline(inputFile, inputLine))
    {
        if(inputLine.empty())
        {
            continue;
        }

        if(inputLine.find('|') != std::string::npos)
        {
            auto separator = inputLine.find('|');
            //building X|Y
            auto X = std::stoi(inputLine.substr(0,separator));
            auto Y = std::stoi(inputLine.substr(separator+1));
            result.rules[X].push_back(Y);
        }
        else
        {
            int currentCounter = 0;
            std::vector<int> singleUpdate;
            for(int i = 0; i < inputLine.size(); ++i)
            {
                if(inputLine[i] == ',')
                {
                    singleUpdate.push_back(std::stoi(inputLine.substr(currentCounter, i - currentCounter)));
                    currentCounter = i + 1;
                }
            }
            singleUpdate.push_back(std::stoi(inputLine.substr(currentCounter)));

            result.updates.push_back(std::move(singleUpdate));
        }
    }
    return result;
}

bool isValidUpdate(std::vector<int> &singleUpdate, std::unordered_map<int, std::vector<int>> &rules)
{
    auto singleUpdateSize = singleUpdate.size();

    std::unordered_map<int, int> updatePosMap;

    for(auto i=0; i<singleUpdateSize; ++i)
    {
        auto pageNr = singleUpdate[i];
        updatePosMap[pageNr] = i;
    }

    for(int i = 0; i < singleUpdateSize; ++i)
    {
        //for rule X|Y
        int X = singleUpdate[i];

        auto it = rules.find(X);
        if(it == rules.end())
        {
            continue;
        }

        for(int Y : it->second)
        {
            auto posY = updatePosMap.find(Y);
            if(posY == updatePosMap.end())
            {
                continue;
            }

            if(i >= posY->second)
            {
                return false;
            }
        }
    }
    return true;
}

std::vector<int> sortUpdate(std::vector<int> &singleUpdate, std::unordered_map<int, std::vector<int>> &rules)
{
    std::unordered_map<int, std::vector<int>>adjacentElemInUpdate;
    std::unordered_map<int, int>adjacentElemCounterMap;

    for(auto elem : singleUpdate)
    {
        adjacentElemCounterMap[elem] = 0;
    }

    //rule X|Y
    for(auto X : singleUpdate)
    {
        auto it = rules.find(X);
        if(it == rules.end())
        {
            continue;
        }

        for(auto Y : it->second)
        {
            if(adjacentElemCounterMap.find(Y) != adjacentElemCounterMap.end())
            {
                adjacentElemInUpdate[X].push_back(Y);
                adjacentElemCounterMap[Y] += 1;
            }
        }
    }

    std::queue<int> queuedElements; //counter zero elems
    for(auto &elem : adjacentElemCounterMap)
    {
        if(elem.second == 0)
        {
            queuedElements.push(elem.first);
        }
    }

    std::vector<int> sortedUpdate;

    while(!queuedElements.empty())
    {
        auto X = queuedElements.front();
        queuedElements.pop();
        sortedUpdate.push_back(X);

        for(auto Y : adjacentElemInUpdate[X])
        {
            adjacentElemCounterMap[Y] -= 1;
            if(adjacentElemCounterMap[Y] == 0)
            {
                queuedElements.push(Y);
            }
        }
    }
    return sortedUpdate;
}

int main()
{
    std::ifstream inputFile("day5_input.txt");
    if(!inputFile)
    {
        std::cout << "cannot open file" << std::endl;   
    }

    auto data = getRulesAndUpdates(inputFile);

    long middleSumForCorrect = 0;
    long middleSumForReordered = 0;

    for(auto &singleUpdate : data.updates)
    {
        bool isInCorrectOrder = isValidUpdate(singleUpdate, data.rules);
        auto singleUpdateSize = singleUpdate.size();

        if(isInCorrectOrder)
        {
            middleSumForCorrect += singleUpdate[singleUpdateSize/2];
        }
        else
        {
            auto sortedUpdate = sortUpdate(singleUpdate, data.rules);
            middleSumForReordered += sortedUpdate[singleUpdateSize/2];
        }
    }

    std::cout << "total sum of middle elements in valid updates is: " << middleSumForCorrect << "\n";
    std::cout << "total sum of middle elements in reordered incorrect updates is: " << middleSumForReordered << "\n";
}