#include <print>
#include <fstream>
#include <vector>
#include <algorithm>

struct info {
    int num;
    int freq;
};

int main()
{
    std::ifstream ifs{"p1input.txt"};
    std::vector<int> freq(1000, 0);
    for (std::string s; std::getline(ifs, s); ) {
        ++freq[std::stoi(s)];
    }

    std::vector<info> v;
    for (int i{}; i<1000; ++i) {
        if (freq[i] > 0) v.push_back({i, freq[i]});
    }

    std::sort(v.begin(), v.end(), [](const info& a, const info& b) {return a.freq > b.freq;});
    std::println("{}", (long long)v[0].num*(long long)v[1].num*(long long)v[2].num);

    int n {(int)v.size()-1};
    std::println("{}", (long long)v[n].num*(long long)v[n-1].num*(long long)v[n-2].num);
}
