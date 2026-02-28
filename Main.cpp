#include <iostream>
#include <format>
#include <vector>
#include <numeric>

class StarAndBar
{
private:
    std::pair<int, int> computeStarBar(int n, int k, int m = 0)
    {
        int topMatrix = (m == 0) ? (n + k - 1) : (n - (k * m) + k - 1);
        int botMatrix = (k - 1);

        return {topMatrix, botMatrix};
    }

    unsigned long long factorial(int n)
    {
        if (n <= 1)
            return 1;

        int result;
        result = n * factorial(n - 1);

        return result;
    }

    unsigned long long computeComb(int n, int k)
    {
        return factorial(n) / (factorial(k) * factorial(n - k));
    }

public:
    unsigned long long stdComb(int n, int k, int m = 0)
    {
        auto [nNew, kNew] = computeStarBar(n, k, m);

        return computeComb(nNew, kNew);
    }

    unsigned long long stdCombBound(int n, int k, std::vector<int> &l)
    {
        if (l.size() != k)
        {
            throw std::invalid_argument("Vector of minimums must be equal to k");
        }

        int lTotal = std::accumulate(l.begin(), l.end(), 0);
        int nRemaining = n - lTotal;

        if (nRemaining < 0)
        {
            return 0;
        }

        auto [nNew, kNew] = computeStarBar(nRemaining, k);

        return computeComb(nNew, kNew);
    }
};

int main()
{
    StarAndBar starry;

    int nBase = 10;
    int kBase = 4;
    int mBase = 0;
    std::vector<int> lBound = {};

    try
    {
        unsigned long long result = 0;

        if (!lBound.empty())
        {
            result = starry.stdCombBound(nBase, kBase, lBound);
            std::cout << std::format("For {} objects with {} groups.\nCombinations: {}", nBase, kBase, result);
        }

        else if (mBase == 0)
        {
            result = starry.stdComb(nBase, kBase, mBase);
            std::cout << std::format("For {} objects with {} groups.\nCombinations: {}", nBase, kBase, result);
        }

        else if (mBase > 0)
        {
            result = starry.stdComb(nBase, kBase, mBase);
            std::cout << std::format("For {} objects with {} groups, minimum of {}.\nCombinations: {}", nBase, kBase, mBase, result);
        }
    }
    catch (const std::invalid_argument &e)
    {
        std::cout << e.what();
    }

    return 0;
}