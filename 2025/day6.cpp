#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    int n; cin >> n;
    cin.ignore();
    vector<vector<ll>> nums(n);
    for (int i = 0; i < n; i++) {
        string line;
        getline(cin, line);

        stringstream ss(line);
        ll x;
        while (ss >> x) {
            nums[i].push_back(x);
        }
    }

    // for (auto& vec: nums) {
    //     for (auto x: vec)
    //         cout << x << ' ';
    //     cout << '\n';
    // }

    int m = nums[0].size();
    for (int i = 0; i < n; i++) {
        assert(nums[i].size() == m);
    }

    string ops_line;
    getline(cin, ops_line);
    stringstream ss(ops_line);

    cerr << "m" << " " << m << '\n';

    ll res = 0;
    for (int j = 0; j < m; j++) {
        string op;
        ss >> op;
        
        if (op == "*") {
            ll cur = 1;
            for (int i = 0; i < n; i++) {
                cur *= nums[i][j];
            }
            res += cur;
        }
        else if (op == "+") {
            ll cur = 0;
            for (int i = 0; i < n; i++) {
                cur += nums[i][j];
            }
            res += cur;
        }
        else {
            throw runtime_error("not valid character");
        }
    }
    cout << res;
    return 0;
}