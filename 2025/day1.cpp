#include <iostream>
using namespace std;

int main() {
    int res = 0;

    int cur = 50;
    string inp;
    while (cin >> inp) {
        int left = (inp[0] == 'L');

        string num(inp.begin() + 1, inp.end());

        int rotations = stoi(num);

        res += rotations / 100;
        rotations = rotations % 100;
        
        if (left) {
            if (cur == 0) {
                cur = cur - rotations + 100;
            }
            else {
                cur -= rotations;
                if (cur < 0) {
                    cur += 100;
                    res++;
                }
            }
            if (cur == 0)
                res++;
        }
        else {
            // if (cur == 0) {
            //     cur += rotations;
            // }
            cur += rotations;
            // if (cur == 100) {
            //     cur = 0;
            //     res++;
            // }
            if (cur > 99) {
                // if (cur != 100)
                res++;
                cur -= 100;
            }
        }
        // cerr << i++ << ' ' << cur << ' ' << res << '\n';
    }

    cout << res;

    return 0;
}