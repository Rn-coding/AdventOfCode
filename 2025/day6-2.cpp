#include <bits/stdc++.h>
using namespace std;
using ll = int64_t;

int main() {
    int n; cin >> n;
    cin.ignore();
    vector<string> nums(n);
    for (int i = 0; i < n; i++) {
        getline(cin, nums[i]);
    }

    for (auto& vec: nums) {
        for (auto x: vec)
            cerr << x << ' ';
        cerr << '\n';
    }

    string ops_line;
    getline(cin, ops_line);

    int m = ops_line.size();

    ll res = 0;

    ll cur = 0;
    bool op = 0;

    for (int i = 0; i < m; i++) {
        // next character is + or *, top row is only space
        if (i < m-1 && ops_line[i+1] != ' ') {
            res += cur;
            cur = 0;
            continue;
        }

        int digit = 0;
        for (int j = 0; j < n; j++) {
            if (nums[j][i] != ' ')
                digit = digit * 10 + (nums[j][i] - '0');
        }

        if (ops_line[i] == '*') {
            cur = 1;
            op = 1;
        }
        else if (ops_line[i] == '+') {
            cur = 0;
            op = 0;
        }

        if (op == 1)
            cur *= digit;
        else if (op == 0)
            cur += digit;

        cerr << digit << ' ';
    }
    res += cur;

    cout << res;

    return 0;
}