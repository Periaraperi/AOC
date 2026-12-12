#include <print>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <limits>

std::vector<std::string> parse_by(char delim, const std::string& s)
{
    std::vector<std::string> result; result.emplace_back();
    for (const auto& c:s) {
        if (c == delim) result.emplace_back();
        else result.back().push_back(c);
    }
    return result;
}

enum class operation {
    FROM,
    BETWEEN
};

struct info {
    int x {}, y {};
    operation op {operation::FROM};
    std::string a, b;
};

std::unordered_map<std::string, info> mp;
std::unordered_map<std::string, std::pair<int, int>> coords;
constexpr int INF {std::numeric_limits<int>::max()};

void process(const std::vector<std::string>& v)
{
    // v[0] - id
    // v[1] - "is"
    coords[v[0]] = {INF, INF};
    if (v[2] == "at") {
        const auto p {parse_by(',', v.back())};
        coords[v[0]] = {std::stoi(p[0]), std::stoi(p[1])};
    }
    else if (v[2] == "between") {
        const info i {0, 0, operation::BETWEEN, v[3], v.back()};
        mp[v[0]] = i;
    }
    else {
        const auto p {parse_by(',', v[2])};
        const info i {std::stoi(p[0]), std::stoi(p[1]), operation::FROM, v.back()};
        mp[v[0]] = i;
    }
}

void search(const std::string& s)
{
    if (coords[s].first != INF) return;

    const auto& i {mp[s]};
    if (i.op == operation::FROM) {
        if (coords[i.a].first == INF) search(i.a);
        coords[s] = {coords[i.a].first + i.x, coords[i.a].second + i.y};
    }
    else {
        if (coords[i.a].first == INF) search(i.a);
        if (coords[i.b].first == INF) search(i.b);

        coords[s] = {(coords[i.a].first + coords[i.b].first)/2, (coords[i.a].second + coords[i.b].second)/2};
    }
}

int main()
{
    std::ifstream ifs{"d7input.txt"};
    //std::ifstream ifs{"test.txt"};

    for (std::string s{}; std::getline(ifs, s); ) {
        const auto p {parse_by(' ', s)};
        process(p);
    }

    search("SHOVEL");
    std::println("SHOVEL is at {},{}", coords["SHOVEL"].first, coords["SHOVEL"].second);
}
