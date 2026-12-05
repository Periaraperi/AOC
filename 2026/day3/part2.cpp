#include <print>
#include <fstream>
#include <vector>
#include <set>
#include <algorithm>

// 141 141

int main()
{
    std::ifstream ifs{"d3input.txt"};
    //std::ifstream ifs{"test.txt"};
    std::vector<std::string> grid;
    for (std::string s; std::getline(ifs, s); ) {
        grid.push_back(s);
    }

    std::set<std::vector<std::pair<int, int>>> st;
    int n {(int)grid.size()};
    int count {};
    for (int i{}; i<n; ++i) {
        for (int j{}; j<n; ++j) {
            if (grid[i][j] == '#') {
                for (int jj{j+1}; jj<n; ++jj) {
                    if (grid[i][jj] == '#') {
                        int len {jj-j};
                        if (i+len < n && grid[i+len][j] == '#' && grid[i+len][jj] == '#') {
                            std::vector<std::pair<int, int>> v;
                            v.push_back({i, j});
                            v.push_back({i, jj});
                            v.push_back({i+len, j});
                            v.push_back({i+len, jj});
                            std::sort(v.begin(), v.end());
                            st.insert(v);
                            ++count;
                        }
                    }
                }
            }
        }
    }

// ..........#............
// ....#..................
//
// ..........#............
// ....................#..

// .#...
// ....#
// .....
// #....
// ...#.
//
// ...#.
// #....
// .....
// ....#
// .#...
//
//
//..#..
//.....
//#...#
//.....
//..#..
    auto check_bounds = [&](int i, int j) {
        return i<n && i>=0 && j<n && j>=0;
    };

    for (int i{}; i<n; ++i) {
        for (int j{}; j<n; ++j) {
            if (grid[i][j] == '#') {
                for (int ii{i+1}; ii<n; ++ii) {
                    for (int jj{}; jj<n; ++jj) {
                        if (grid[ii][jj] == '#') {
                            std::vector<std::pair<int, int>> v;
                            v.push_back({i, j});
                            v.push_back({ii, jj});
                            int l1 {ii-i};
                            int l2 {std::abs(jj-j)};
                            if (j<jj) {
                                if (check_bounds(i+l2, j-l1) && check_bounds(ii+l2, jj-l1) && 
                                    grid[i+l2][j-l1] == '#' && grid[ii+l2][jj-l1] == '#') {
                                    v.push_back({i+l2, j-l1});
                                    v.push_back({ii+l2, jj-l1});
                                    std::sort(v.begin(), v.end());
                                    for (const auto& [x, y]:v) {
                                        std::println("{} {}", x, y);
                                    }
                                    if (st.find(v) == st.end()) {
                                        st.insert(v);
                                        ++count;
                                    }
                                }
                            }
                            else {
                                if (check_bounds(i+l2, j+l1) && check_bounds(ii+l2, jj+l1) && 
                                    grid[i+l2][j+l1] == '#' && grid[ii+l2][jj+l1] == '#') {
                                    v.push_back({i+l2, j+l1});
                                    v.push_back({ii+l2, jj+l1});
                                    std::sort(v.begin(), v.end());
                                    for (const auto& [x, y]:v) {
                                        std::println("{} {}", x, y);
                                    }
                                    if (st.find(v) == st.end()) {
                                        st.insert(v);
                                        ++count;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    std::println("{}", count);
}

