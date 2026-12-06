#include <print>
#include <fstream>
#include <vector>
#include <string>
#include <limits>

// brute force generating all permutation solution that only works for part1 and still takes several seconds to output the answer.

std::string S {"roygbv"};

int calculate_min(const std::string& barcode)
{
    int n {(int)barcode.size()};
    for (int pattern_len{1}; pattern_len<=n; ++pattern_len) {
        std::string p{barcode.substr(0, pattern_len)};
        bool ok {true};
        for (int i{}; i<n; ++i) {
            if (p[i%pattern_len] != barcode[i]) {
                ok = false;
                break;
            }
        }
        if (ok) return pattern_len;
    }
    return n;
}

void permute(int curr, std::string& barcode, int& mn)
{
    int n {(int)barcode.size()};
    if (curr == n) {
        mn = std::min(mn, calculate_min(barcode));
        return;
    }
    if (barcode[curr] != '?') {
        permute(curr+1, barcode, mn);
        return;
    }
    for (const auto& c:S) {
        barcode[curr] = c;
        permute(curr+1, barcode, mn);
        barcode[curr] = '?';
    }
}

int main()
{
    std::ifstream ifs{"d4input.txt"};
    //std::ifstream ifs{"test.txt"};
    std::vector<std::string> barcodes;
    for (std::string s; std::getline(ifs, s); ) {
        barcodes.push_back(s);
    }

    auto only_one_unique_letter_or_all_question_marks = [](const std::string& s) {
        char ch {' '};
        for (const auto& c:s) {
            if (c != '?') {
                if (ch == ' ') ch = c;
                else if (ch != c) return false;
            }
        }
        return true;
    };

    int total {};
    for (auto& b:barcodes) {
        if (only_one_unique_letter_or_all_question_marks(b)) ++total;
        else {
            int mn {std::numeric_limits<int>::max()};
            permute(0, b, mn);
            total += mn;
        }
    }
    std::println("Total = {}", total);
}
