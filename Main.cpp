#include <iostream>
#include <vector>
#include <numeric>
#include <string>
#include <sstream>
#include <map>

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

        return n * factorial(n - 1);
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

std::vector<int> parseList(const std::string &s)
{
    std::vector<int> result;

    size_t open = s.find('[');
    size_t close = s.find(']');

    std::string inner = s.substr(open + 1, close - open - 1);

    std::stringstream ss(inner);
    std::string token;

    while (std::getline(ss, token, ','))
    {
        result.push_back(std::stoi(token));
    }

    return result;
}

int main()
{
    StarAndBar starry;

    std::string line;
    std::cout << "Star and Bar Calculator. Enter 'quit' to exit.\n";

    while (true)
    {
        std::cout << ">>> ";
        std::getline(std::cin, line);

        if (line == "quit")
        {
            break;
        }

        std::istringstream ss(line);
        std::string token, cmd;
        std::map<std::string, std::string> params;

        ss >> cmd;
        while (ss >> token)
        {
            size_t eq = token.find('=');
            std::string key = token.substr(0, eq);
            std::string val = token.substr(eq + 1);
            params[key] = val;
        }

        if (cmd == "solve")
        {
            int n = std::stoi(params["n"]);
            int k = std::stoi(params["k"]);

            if (params.count("l"))
            {
                std::vector<int> l = parseList(params["l"]);
                std::cout << starry.stdCombBound(n, k, l) << "\n";
            }
            else if (params.count("m"))
            {
                int m = std::stoi(params["m"]);
                std::cout << starry.stdComb(n, k, m) << "\n";
            }
            else
            {
                std::cout << starry.stdComb(n, k) << "\n";
            }
        }
    };

    return 0;
}