#include <iostream>
using namespace std;

int main() {
    int res = 0;
    string s;
    while (cin >> s) {
        int n = s.size();
        int dig1_idx = 0, dig2 = 0;
        for (int i = 1; i < n-1; i++) {
            if (s[i] > s[dig1_idx])
                dig1_idx = i;
        }

        for (int i = dig1_idx + 1; i < n; i++) {
            dig2 = std::max(dig2, s[i]-'0');
        }
        int dig1 = s[dig1_idx] - '0';
        res += 10 * dig1 + dig2;
    }
    cout << res;
    return 0;
}