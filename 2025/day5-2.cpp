#include <bits/stdc++.h>
using namespace std;
using ll = int64_t;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; cin >> n;
    vector<pair<ll, ll>> intervals(n);
    for (int i = 0; i < n; i++) {
        char hyphen;
        cin >> intervals[i].first;
        cin >> hyphen;
        cin >> intervals[i].second;
    }
    std::sort(intervals.begin(), intervals.end(), [] (auto& a, auto& b) {
        return a.first < b.first;
    });

    // for (auto [st, end]: intervals) {
    //     cerr << st << ' ' << end << '\n';
    // }

    ll res = 0;
    ll prev = 0;
    for (auto [st, end]: intervals) {
        if (prev > end)
            continue;
        res = res + end - std::max(st, prev) + 1;
        // cerr << res << ' ';
        prev = std::max(end + 1, prev);
    }

    cout << res;

    return 0;
}