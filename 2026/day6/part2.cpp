#include <print>
#include <fstream>
#include <string>
#include <vector>
#include <queue>
#include <limits>
#include <set>
#include <map>
#include <utility>

constexpr int N {2027};
constexpr int INF {std::numeric_limits<int>::max()};

std::vector<std::string> parse_by(char delim, const std::string& s)
{
    std:;std::vector<std::string> result; result.emplace_back();
    for (const auto& c:s) {
        if (c == delim) result.emplace_back();
        else result.back().push_back(c);
    }
    return result;
}

struct cell {int row {INF}; int col {INF}; };

void bfs(int start, const std::vector<std::vector<int>>& graph, std::vector<int>& dis)
{
    std::queue<int> q;
    q.push(start);
    dis[start] = 0;

    std::array<bool, N> vis {};

    while (!q.empty()) {
        const auto v {q.front()}; q.pop();
        if (vis[v]) continue;
        vis[v] = true;
        for (const auto& u:graph[v]) {
            if (!vis[u]) {
                dis[u] = dis[v]+1;
                q.push(u);
            }
        }
    }
}

int main()
{
    std::ifstream ifs{"d6input.txt"};
    //std::ifstream ifs{"test.txt"};

    std::vector<std::vector<int>> graph(N);
    for (std::string input; std::getline(ifs, input); ) {
        const auto v1 {parse_by('-', input)};
        const auto v2 {parse_by(',', v1.back())};
        const int a {std::stoi(v1.front())};
        for (const auto& x:v2) {
            const int b {std::stoi(x)};
            graph[a].emplace_back(b);
            graph[b].emplace_back(a);
        }
    }
    std::array<cell, N> coords {};

    coords[1] = {47, 30};
    coords[2] = {29, 59};
    coords[3] = {56, 35};
    std::vector<int> anchors {1, 2, 3};

    std::vector<std::vector<int>> distances(N, std::vector<int>(N));
    for (int i{1}; i<N; ++i) {
        if (graph[i].empty()) continue; // input has numbers from 1->1700 and 2026. some slots in array are useless but it is easier to code this way
        bfs(i, graph, distances[i]);
    }

    auto find_new_candidates = [&coords](int x, const std::vector<int>& anchors, const std::vector<std::vector<int>>& distances) {
        std::map<std::pair<int, int>, int> mp;
        for (const auto& j:anchors) {
            int a {distances[j][x]};
            std::set<std::pair<int, int>> st;
            for (int i{}; i<=a; ++i) {
                st.insert(std::pair{coords[j].row+i, coords[j].col+(a-i)});
                st.insert(std::pair{coords[j].row-i, coords[j].col-(a-i)});
                st.insert(std::pair{coords[j].row+i, coords[j].col-(a-i)});
                st.insert(std::pair{coords[j].row-i, coords[j].col+(a-i)});
            }
            for (const auto& p:st) ++mp[p];
        }
        std::vector<cell> candidates;
        for (const auto& [r, c]:mp) {
            if (c == anchors.size()) {
                candidates.emplace_back(cell{r.first, r.second});
            }
        }
        return candidates;
    };

    for (int i{4}; i<2026; ++i) {
        auto cc {find_new_candidates(i, anchors, distances)};
        if (cc.size() == 1) {
            std::println("New node {} added as anchor", i);
            anchors.emplace_back(i);
            coords[i] = {cc.front().row, cc.front().col};
        }
        cc = find_new_candidates(2026, anchors, distances);
        if (cc.size() == 1) {
            std::println("FOUND coordinate for 2026 {},{}", cc.front().row, cc.front().col);
            break;
        }
    }
}
