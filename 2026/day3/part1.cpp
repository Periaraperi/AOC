#include <print>
#include <fstream>
#include <vector>

// 141 141

int main()
{
    std::ifstream ifs{"d3input.txt"};
    //std::ifstream ifs{"test.txt"};
    std::vector<std::string> grid;
    for (std::string s; std::getline(ifs, s); ) {
        grid.push_back(s);
    }

// .#...
// ....#
// .....
// #....
// ...#.

    int n {(int)grid.size()};
    int count {};
    for (int i{}; i<n; ++i) {
        for (int j{}; j<n; ++j) {
            if (grid[i][j] == '#') {
                for (int jj{j+1}; jj<n; ++jj) {
                    if (grid[i][jj] == '#') {
                        int len {jj-j};
                        if (i+len < n && grid[i+len][j] == '#' && grid[i+len][jj] == '#') ++count;
                    }
                }
            }
        }
    }
    std::println("{}", count);
}

