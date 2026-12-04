#include <iostream>
#include <cstdint>
using namespace std;
using ll = int64_t;

int main() {
    ll res = 0;
    string s;
    while (cin >> s) {
        int n = s.size();
        ll num = 0;
        int st = 0;
        // find lexicographically largest series of exactly 12 characters
        for (int d = 1; d <= 12; d++) {
            int idx = st;
            for (int i = idx + 1; i < n - (12 - d); i++) {
                if (s[i] > s[idx])
                    idx = i;
            }
            int digit = s[idx] - '0';
            st = idx + 1;
            num = num * 10 + digit;
        }
        res += num;
    }
    cout << res;
    return 0;
}