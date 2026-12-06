#include <print>
#include <fstream>
#include <vector>

int main()
{
    std::ifstream ifs{"d3input.txt"};
    //std::ifstream ifs{"test.txt"};
    std::vector<std::string> grid;
    for (std::string s; std::getline(ifs, s); ) {
        grid.push_back(s);
    }

    int n {(int)grid.size()};
    int c1{}, c2{};

    auto check_bounds = [&](int i, int j) {
        return i<n && i>=0 && j<n && j>=0;
    };

    for (int i{}; i<n; ++i) {
        for (int j{}; j<n; ++j) {
            if (grid[i][j] =='#') {
                for (int di{}; di<=n-i-1; ++di) {
                    for (int dj{1}; dj<=n-j-1; ++dj) {
                        int i2 {i+di};
                        int j2 {j+dj};
                        if (grid[i2][j2] == '#') {
                            int i3 {i+dj};
                            int j3 {j-di};

                            int i4 {i2+dj};
                            int j4 {j2-di};
                            if (check_bounds(i3, j3) && check_bounds(i4, j4) &&
                                grid[i3][j3] == '#' && grid[i4][j4] == '#') {
                                ++c2;
                                if (di==0) ++c1; // axis aligned only
                            }
                        }
                    }
                }
            }
        }
    }
    std::println("part1 {}, part2 {}", c1, c2);
}

