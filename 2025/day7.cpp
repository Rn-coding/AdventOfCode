#include <bits/stdc++.h>
using namespace std;
using ll = int64_t;


int main() {
    vector<string> grid;
    string inp;
    while (cin >> inp) {
        grid.push_back(inp);
    }

    int m = grid.size();
    int n = grid[0].size();

    ll res = 0;
    for (int i = 0; i < m-1; i++) {
        for (int j = 0; j < n; j++) {
            if (grid[i][j] == '|') {
                if (grid[i+1][j] == '^') {
                    res++;
                    assert(grid[i+1][j-1] != '^');
                    assert(grid[i+1][j+1] != '^');
                    grid[i+1][j-1] = grid[i+1][j+1] = '|';
                }
                else {
                    grid[i+1][j] = '|';
                }
            }
        }
    }
    for (auto& s: grid)
        cout << s << '\n';
    
    // for (int j = 0; j < n; j++) {
    //     res += grid[m-1][j] == '*';
    // }

    cerr << res;
    

    return 0;
}