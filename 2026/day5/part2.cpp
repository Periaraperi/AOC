#include <print>
#include <fstream>
#include <string>
#include <vector>
#include <array>

std::string to_octal(int n)
{
    if (n == 0) return "0";

    std::string s{};
    while (n > 0) {
        s.push_back((n%8)+'0');
        n /= 8;
    }
    std::reverse(s.begin(), s.end());
    return s;
}

void do_op(const std::string& op, std::string& current_num)
{
    std::string before_change {current_num};
    if (op == "bksp") {
        if (!current_num.empty()) current_num.pop_back();
        if (current_num.empty()) current_num = "0";
    }
    else if (op == "oct") {
        current_num = to_octal(std::stoi(current_num));
    }
    else if (op.size() == 2) {
        if (op[0] == '*') {
            int n {std::stoi(current_num)};
            n *= std::stoi(op.substr(1));
            current_num = std::to_string(n);
        }
        if (op[0] == '/') {
            int n {std::stoi(current_num)};
            n /= std::stoi(op.substr(1));
            current_num = std::to_string(n);
        }
    }
    else if (op.size() == 1) {
        if (current_num == "0") current_num = "";
        current_num.push_back(op[0]);
    }
    else { // A->B
        char a {op[0]};
        char b {op[op.size()-1]};
        for (auto& c:current_num) {
            if (c == a) c = b;
        }
    }
}

std::array<std::array<bool, 10>, 10000> visited {{}};
void search(const std::vector<std::string>& ops, int curr_number, int index, long long& total)
{
    int n {(int)ops.size()};
    if (visited[curr_number][index]) return;
    bool ok {true};
    for (const auto& b:visited[curr_number]) {
        if (b) {
            ok = false;
            break;
        }
    }
    visited[curr_number][index] = true;
    if (ok) total += curr_number;
    for (int i{}; i<n; ++i) {
        std::string s {std::to_string(curr_number)};
        do_op(ops[i], s);
        if (s.size() > 4) continue;
        search(ops, std::stoi(s), i, total);
    }
}

std::vector<std::string> parse(const std::string& s)
{
    std::vector<std::string> v; v.emplace_back();
    for (int i{}; i<(int)s.size(); ++i) {
        if (s[i] == '[' || s[i] == ']') continue;
        if (s[i] == ' ') v.emplace_back();
        else v.back().push_back(s[i]);
    }
    return v;
}

int main()
{
    std::ifstream ifs{"d5input.txt"};
    //std::ifstream ifs{"test.txt"};

    std::string input; std::getline(ifs, input);

    std::vector<std::string> ops{parse(input)};
    int n {(int)ops.size()};
    
    std::string num {"0"};
    long long total {};

    search(ops, 0, 0, total);

    std::println("Total {}", total);
}
