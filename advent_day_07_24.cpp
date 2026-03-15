#include <iostream>
#include <sstream>
#include <string>
#include <fstream>
#include <vector>
#include <set>

struct Equation
{
    long long target;
    std::vector<int> nums;
};

std::vector<Equation> fetchInput(const std::string& file)
{
    std::ifstream inputFile(file);
    if(!inputFile)
    {
        std::cout << "cannot open file" << std::endl;   
        return {};
    }

    std::string inputLine;
    std::vector<Equation> equations;

    while(getline(inputFile, inputLine))
    {
        if(inputLine.empty())
        {
            continue;
        }

        const auto colonPos = inputLine.find(':');
        if(colonPos == std::string::npos)
        {
            continue;
        }

        Equation eq;

        eq.target = std::stoll(inputLine.substr(0, colonPos));

        std::string allNums = inputLine.substr(colonPos + 1);
        std::stringstream ss(allNums);

        int numValues;
        while(ss >> numValues)
        {
            eq.nums.push_back(numValues);
        }

        if(!eq.nums.empty())
        {
            equations.push_back(eq);
        }

    }

    return equations;
}

bool isEquationSolvableBitmask(const std::vector<int>& nums, long long target)
{
    int n = nums.size();

    if(n == 0)
    {
        return false;
    }

    if(n == 1)
    {
        return nums[0] == target;
    }

    int gaps = n - 1;

    long long totalMasks = 1LL << gaps;

    for(auto mask = 0; mask < totalMasks; ++mask)
    {
        long long accumulatedTotal = nums[0];

        for(int i = 0; i < gaps; ++i)
        {
            int x = nums[i + 1];

            bool useMultiply = ((mask & (1LL << i)) != 0);

            if(useMultiply)
            {
                accumulatedTotal = accumulatedTotal * x;
            }
            else
            {
                accumulatedTotal = accumulatedTotal + x;
            }
        }

        if(accumulatedTotal == target)
        {
            return true;
        }
    }

    return false;
}

//part2

struct DfState
{
    int idx;
    long long accumulatedValue;
    
    bool operator<(const DfState& other) const
    {
        if(idx != other.idx)
        {
            return idx < other.idx;
        }

        return accumulatedValue < other.accumulatedValue;
    }
};

int countDigits(int num)
{
    if(num == 0)
    {
        return 1;
    }

    int digits = 0;
    while(num > 0)
    {
        num /= 10;
        ++digits;
    }
    return digits;
}

long long powerOfTen(int digits)
{
    long long poweredRes = 1;
    while(digits-- > 0)
    {
        poweredRes *= 10;
    }

    return poweredRes;
}

long long concat(long long left, int right)
{
    const auto digits = countDigits(right);
    auto concatResult = left * powerOfTen(digits) + right;
    return concatResult;
}

bool searchIfAnyOperatorsMakeTarget(const std::vector<int>& nums, long long target, int idx, long long accumulated, const std::vector<bool>& hasZeroSuffix, std::set<DfState>& seenFailed)
{
    if(idx == nums.size())
    {
        return accumulated == target;
    }

    DfState state{idx, accumulated};
    if(seenFailed.find(state) != seenFailed.end())
    {
        return false;
    }

    if(accumulated > target && !hasZeroSuffix[idx])
    {
        seenFailed.insert(state);
        return false;
    }

    const auto x = nums[idx];

    if(searchIfAnyOperatorsMakeTarget(nums, target, idx + 1, accumulated + x, hasZeroSuffix, seenFailed))
    {
        return true;
    }

    if(searchIfAnyOperatorsMakeTarget(nums, target, idx + 1, accumulated * x, hasZeroSuffix, seenFailed))
    {
        return true;
    }

    auto concatenatedVal = concat(accumulated, x);
    if(searchIfAnyOperatorsMakeTarget(nums, target, idx + 1, concatenatedVal, hasZeroSuffix, seenFailed))
    {
        return true;
    }

    seenFailed.insert(state);
    return false;

}

bool isEquationSolvablePart2(const std::vector<int>& nums, long long target)
{
    if(nums.empty())
    {
        return false;
    }

    if(nums.size() == 1)
    {
        return nums[0] == target;
    }

    std::vector<bool> hasZeroSuffix(nums.size() + 1, false);
    for(auto i = (int)nums.size() - 1; i >= 0; --i)
    {
        hasZeroSuffix[i] = hasZeroSuffix[i + 1] || (nums[i] == 0);
    }

    std::set<DfState> seenFailedStates;
    return searchIfAnyOperatorsMakeTarget(nums, target, 1, nums[0], hasZeroSuffix, seenFailedStates);
}

int main()
{
    const auto equations = fetchInput("day7_input.txt");

    long long totalP1 = 0;

    for(const auto& eq : equations)
    {
        if(isEquationSolvableBitmask(eq.nums, eq.target))
        {
            totalP1 += eq.target;
        }
    }
    std::cout << "total callibration result in part 1 is: " << totalP1 << "\n";

    long long totalP2 = 0;

    for(const auto& eq : equations)
    {
        if(isEquationSolvablePart2(eq.nums, eq.target))
        {
            totalP2 += eq.target;
        }
    }

    std::cout << "total callibration result in part 2 is: " << totalP2 << "\n";
    return 0;
}