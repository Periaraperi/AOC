#include <print>
#include <fstream>

int main()
{
    std::ifstream ifs{"d2p1.txt"};
    std::string s;
    std::string p{"roygbvroygbv"};
    std::getline(ifs, s);
    int dist{};

    auto func = [&](char curr, char t) {
        int i{};
        int j{};
        for (int x{}; x<(int)p.size(); ++x) {
            if (p[x] == curr) {
                i = x;
                break;
            }
        }
        for (int x{i+1}; x<(int)p.size(); ++x) {
            if (p[x] == t) {
                j = x;
                break;
            }
        }
        return j-i;
    };

    char curr {'r'};
    for (int i{}; i<(int)s.size(); ++i) {
        dist += func(curr, s[i]);
        curr = s[i];
    }
    std::println("{}", dist);
} 

