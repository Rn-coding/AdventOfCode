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

    int st = grid[0].find('S');
    cout << "start: " << st << '\n';

    grid[0][st] = '*';

    vector<vector<ll>> dp(m, vector<ll>(n));
    dp[0][st] = 1;

    for (int i = 0; i < m-1; i++) {
        for (int j = 0; j < n; j++) {
            if (grid[i][j] == '*') {
                if (grid[i+1][j] == '^') {
                    assert(grid[i+1][j-1] != '^');
                    assert(grid[i+1][j+1] != '^');
                    grid[i+1][j-1] = grid[i+1][j+1] = '*';
                    dp[i+1][j-1] += dp[i][j];
                    dp[i+1][j+1] += dp[i][j];
                }
                else {
                    grid[i+1][j] = '*';
                    dp[i+1][j] += dp[i][j];

                }
            }
        }
    }
    ll res = 0;
    for (int j = 0; j < n; j++) {
        res += dp[m-1][j];
    }

    cerr << res;
    

    return 0;
}