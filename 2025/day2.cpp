#include <bits/stdc++.h>
using namespace std;
using ll = int64_t;


/*
x = inp_text.split(',')
for i in x:
    st, end = i.split('-')[0], i.split('-')[1]
    st_s = str(st)
    st_end = str(end)
    if (len(st_s) != len(st_end)):
        # assert(len(st_end) == len(st_s) + 1)
        print(st, 10**(len(st_s)) - 1)
        print(10**(len(st_end) - 1), end)
    else:
        print(st, end)
*/


ll pow10(int e) {
    ll ans = 1;
    while (e-- > 0)
        ans *= 10;
    return ans;
}

int main() {
    int n; cin >> n;
    
    ll res = 0;
    for (int i = 0; i < n; i++) {
        string start_s, end_s;
        cin >> start_s >> end_s;

        assert(start_s.size() == end_s.size());

        int dig = start_s.size();

        if (dig % 2)
            continue;

        ll base = pow10(dig / 2);

        
        ll start = stoll(start_s);
        ll start2 = start / base;

        ll end = stoll(end_s);
        ll end2 = end / base;

        cout << '\n' << start << ' ' << end << endl;

        for (ll x = start2; x <= end2; x++) {
            ll num = x * base + x;
            if (start <= num && num <= end) {
                res += num;
                cout << num << ' ';
            }
        }
        cout << '\n';
    }
    cerr << res;
    return 0;
}