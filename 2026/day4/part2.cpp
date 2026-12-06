#include <print>
#include <fstream>
#include <string>

int main()
{
    std::ifstream ifs{"d4input.txt"};
    //std::ifstream ifs{"test.txt"};
    std::string barcode;
    for (std::string s; std::getline(ifs, s); ) {
        barcode += s;
    }
    int n {(int)barcode.size()};

    auto check_pattern = [n](int plen, std::string s) {
        for (int i{plen}, j{}; i<n; ++i, j = (j+1)%plen) {
            if (s[i] == '?') continue;
            if (s[i] != '?' && s[j] == '?') s[j] = s[i]; // change pattern
            if (s[i] != s[j]) return false;
        }
        return true;
    };

    int l {1};
    while (!check_pattern(l, barcode)) ++l;
    std::println("Length = {}", l);
}
