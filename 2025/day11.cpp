#include <bits/stdc++.h>
using namespace std;
using ll = int64_t;

int main(int argc, char* argv[]) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<vector<int>> graph;

    vector<string> num_to_code;
    unordered_map<string, int> code;

    int add_idx = 0;
    int start = -1;
    int dest = -1;

    string line;
    while (getline(cin, line)) {
        stringstream ss(line);

        auto getId = [&] (string& node) {
            if (code.count(node)) {
                return code[node];
            }
            int num = add_idx++;
            code[node] = num;

            num_to_code.push_back(node);
            graph.push_back({});

            if (argc == 1) {
                if (node == "you")
                    start = num;
                if (node == "out")
                    dest = num;
            }
            else {
                if (node == argv[1])
                    start = num;
                if (node == argv[2])
                    dest = num;   
            }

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

    /* debug output
    */
    // cout << n << '\n';
    // for (int i = 0; i < n; i++) {
    //     cout << num_to_code[i] << ": ";
    //     for (int v: graph[i]) {
    //         cout << i << ' ' << v << '\n';
    //         cout << num_to_code[v] << ' ';
    //     }
    //     cout << '\n';
    // }
    // cout << start << "->" << dest;

    // vector<int> visited(n, 0);
    // auto hasCycle = [&] (this auto&& self, int cur) {
    //     visited[cur] = 1;
    //     for (int v: graph[cur]) {
    //         if (visited[v] == 1) {
    //             return true;
    //         }
    //         if (!visited[v] && self(v))
    //             return true;
    //     }
    //     visited[cur] = 2;
    //     return false;
    // };

    // assert (hasCycle(start) == 0);

    vector<ll> num_paths(n, -1);        // dp table
    auto dfs = [&] (this auto&& self, int cur) -> ll {
        if (cur == dest) {
            num_paths[cur] = 1;
            return 1;
        }
        ll ans = 0;
        for (auto& v: graph[cur]) {
            if (num_paths[v] == -1) {
                self(v);
            }
            ans += num_paths[v];
        }
        num_paths[cur] = ans;
        return ans;
    };

    dfs(start);
    cout << num_paths[start];

    return 0;
}