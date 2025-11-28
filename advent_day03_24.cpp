#include <vector>
#include <string>
#include <iostream>
#include <fstream>
#include <sstream>
#include <regex>

std::vector<std::pair<int, int>> extractNumForMulPairs(std::istream& input)
{
    const std::regex reg("mul\\(([0-9]{1,3}),([0-9]{1,3})\\)");
    std::stringstream tempText;
    
    tempText << input.rdbuf();
    const auto Text = tempText.str(); 

    std::vector<std::pair<int, int>>extractedPairs;
    for(std::sregex_iterator it(Text.begin(), Text.end(), reg); it != std::sregex_iterator(); ++it)
    {
        auto x = std::stoi((*it)[1].str());
        auto y = std::stoi((*it)[2].str());
        extractedPairs.emplace_back(x, y);
    }

    return extractedPairs;
}

long addProducts(const std::vector<std::pair<int, int>>& extractedPairs)
{
    long total = 0;
    for(const auto& p : extractedPairs)
    {
        int x = p.first;
        int y = p.second;
        total += 1L*x*y;
    }
    return total;
}

std::vector<std::pair<int, int>> filterEnabledMulPairs(std::istream& input)
{
    const std::regex reFiltered("do\\(\\)|don't\\(\\)|mul\\(([0-9]{1,3}),([0-9]{1,3})\\)");
    std::stringstream tempText;
    
    tempText << input.rdbuf();
    const auto Text = tempText.str();

    bool enabledWithDo = true;
    long total = 0;
    std::vector<std::pair<int, int>>extractedPairs;

    for(std::sregex_iterator it(Text.begin(), Text.end(), reFiltered); it != std::sregex_iterator(); ++it)
    {
        const auto& match = *it;
        auto tokenName = match.str();

        if(tokenName == "do()")
        {
            enabledWithDo = true;
        }
        
        else if(tokenName == "don't()")
        {
            enabledWithDo = false;
        }
        
        else if(enabledWithDo)
        {
            auto x = std::stoi((*it)[1].str());
            auto y = std::stoi((*it)[2].str());
            extractedPairs.emplace_back(x, y);
        }

    }

    return extractedPairs;
}

int main()
{
    std::ifstream inputFile("day3_input.txt");

    if(!inputFile)
    {
        std::cout << "cannot open file" << std::endl;
    }

    auto pairs = extractNumForMulPairs(inputFile);
    std::cout << "extracted num pirs to mul" << std::endl;

    auto sumOfProducts = addProducts(pairs);
    std::cout << "sum of products is:" << sumOfProducts << std::endl;

    std::ifstream inputFile2("day3_input.txt");

    if(!inputFile2)
    {
        std::cout << "cannot open file2" << std::endl;
    }

    auto filteredPairs = filterEnabledMulPairs(inputFile2);
    std::cout << "extracted filtered num pirs to mul" << std::endl;

    auto filteredSumOfProducts = addProducts(filteredPairs);
    std::cout << " sum of products for filtered num pairs is:" << filteredSumOfProducts << std::endl;

    return 0;
}