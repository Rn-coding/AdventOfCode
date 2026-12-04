#include <bits/stdc++.h>
using namespace std;
using ll = int64_t;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<vector<int>> graph;

    unordered_map<string, int> code;

    int add_idx = 0;
    int start = -1, dest = -1;
    int dac = -1, fft = -1;

    string line;
    while (getline(cin, line)) {
        stringstream ss(line);

        auto getId = [&] (string& node) {
            if (code.count(node)) {
                return code[node];
            }
            int num = add_idx++;
            code[node] = num;

            graph.push_back({});

            if (node == "svr")
                start = num;
            else if (node == "out")
                dest = num;
            else if (node == "dac")
                dac = num;
            else if (node == "fft")
                fft = num;

            return num;
        };
        
        string cur;
        getline(ss, cur, ':');

        int u = getId(cur);

        string next;
        while (ss >> next) {
            int v = getId(next);
            graph[u].push_back(v);
        }
    }

    int n = graph.size();

    // num paths, state(0,1,2)
    vector<array<ll, 3>> dp(n, {-1,-1,-1});
    
    auto dfs = [&] (this auto&& self, int cur, int state) -> ll {
        if (cur == dest && state == 2) {
            return dp[cur][state] = 1;
        }
        if (dp[cur][state] != -1)
            return dp[cur][state];
        
        int nextState = state + (cur == fft || cur == dac);
        ll ans = 0;
        for (auto& v: graph[cur]) {
            ans += self(v, nextState);
        }
        return dp[cur][state] = ans;
    };

    cout << dfs(start, 0);

    return 0;
}