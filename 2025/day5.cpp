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

    for (auto [st, end]: intervals) {
        cerr << st << ' ' << end << '\n';
    }

    int res = 0;
    ll x;
    while (cin >> x) {
        cerr << x << '\n';
        bool fresh = false;
        for (auto [st, end]: intervals) {
            if (st <= x && x <= end) {
                fresh = true;
                break;
            }
        }
        res += fresh;
    }

    cout << res;

    return 0;
}