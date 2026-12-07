#include <print>
#include <fstream>
#include <string>
#include <vector>
#include <queue>

std::vector<std::string> parse_by(char delim, const std::string& s)
{
    std:;std::vector<std::string> result; result.emplace_back();
    for (const auto& c:s) {
        if (c == delim) result.emplace_back();
        else result.back().push_back(c);
    }
    return result;
}

int main()
{
    std::ifstream ifs{"d6input.txt"};
    //std::ifstream ifs{"test.txt"};

    constexpr int N {2027};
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
    
    std::queue<int> q;
    std::vector<int> edge_count(N);
    for (int i{}; i<N; ++i) {
        edge_count[i] = (int)graph[i].size();
        if (edge_count[i] == 2) {
            q.push(i);
        }
    }
    int ans {};
    std::vector<bool> visited(N, false);
    while (!q.empty()) {
        const auto v {q.front()}; q.pop();
        if (visited[v]) continue;
        visited[v] = true;
        if (edge_count[v] == 0) {
            ans = v;
            break;
        }
        for (const auto& u:graph[v]) {
            if (!visited[u]) {
                --edge_count[u];
                q.push(u);
            }
        }
    }
    std::println("{}", ans);
}
