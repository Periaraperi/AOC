#include <print>
#include <fstream>
#include <vector>

int main()
{
    std::ifstream ifs{"d2p1.txt"};
    //std::ifstream ifs{"test.txt"};
    std::string s;
    std::string p{"roygbvroygbv"};
    std::getline(ifs, s);
    int dist{};
    
    std::vector<int> freq(26, 0);
    for (int i{}; i<(int)s.size(); ++i) {
        ++freq[s[i]-'a'];
    }
    
    std::string q;
    for (int i{}; i<freq['r'-'a']; ++i) { q.push_back('r'); }
    for (int i{}; i<freq['v'-'a']; ++i) { q.push_back('v'); }
    for (int i{}; i<freq['b'-'a']; ++i) { q.push_back('b'); }
    for (int i{}; i<freq['g'-'a']; ++i) { q.push_back('g'); }
    for (int i{}; i<freq['y'-'a']; ++i) { q.push_back('y'); }
    for (int i{}; i<freq['o'-'a']; ++i) { q.push_back('o'); }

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
    for (int i{}; i<(int)q.size(); ++i) {
        dist += func(curr, q[i]);
        curr = q[i];
    }
    std::println("{}", dist);

    //std::println("{} {}", freq['r'-'a'], freq['v'-'a']);
    // rvvvbg -> 6+5+6+6+5+5
    // groovyyoyo  -> rvgyyyoooo
    //                6545665666
    // 20 + 36
    //if (freq['v'-'a'] > 0) { dist += 5; --freq['v'-'a']; }
    //if (freq['b'-'a'] > 0) { dist += 5; --freq['b'-'a']; }
    //if (freq['g'-'a'] > 0) { dist += 5; --freq['g'-'a']; }
    //if (freq['y'-'a'] > 0) { dist += 5; --freq['y'-'a']; }
    //if (freq['o'-'a'] > 0) { dist += 5; --freq['o'-'a']; }

    //if (freq['r'-'a'] > 0) dist += (freq['r'-'a']*6);
    //if (freq['v'-'a'] > 0) dist += (freq['v'-'a']*6);
    //if (freq['b'-'a'] > 0) dist += (freq['b'-'a']*6);
    //if (freq['g'-'a'] > 0) dist += (freq['g'-'a']*6);
    //if (freq['y'-'a'] > 0) dist += (freq['y'-'a']*6);
    //if (freq['o'-'a'] > 0) dist += (freq['o'-'a']*6);
} 


