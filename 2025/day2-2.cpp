#include <bits/stdc++.h>
using namespace std;
using ll = int64_t;

ll pow10(int e) {
    ll ans = 1;
    while (e-- > 0)
        ans *= 10;
    return ans;
}

int main() {
    int n; cin >> n;
    
    // ll res = 0;
    std::unordered_set<ll> res;
    for (int i = 0; i < n; i++) {
        string start_s, end_s;
        cin >> start_s >> end_s;

        assert(start_s.size() == end_s.size());

        ll start = stoll(start_s);
        ll end = stoll(end_s);
        cout << '\n' << start << ' ' << end << endl;
        
        int dig = start_s.size();
        
        for (int div = 2; div <= dig; div++) {
            if (dig % div)
                continue;
            cout << div << ": ";

            ll base = pow10(dig - dig/div);

            ll times = pow10(dig / div);

            ll start2 = start / base;
            ll end2 = end / base;
            cout << start2 << ' ' << end2 << '\n';


            for (ll x = start2; x <= end2; x++) {
                ll num = x;
                for (int mul = 1; mul < div; mul++)
                    num = num * times + x;
                
                if (start <= num && num <= end) {
                    res.insert(num);
                    cout << num << ' ';
                }
            }
            cout << '\n';
        }
        cout << '\n';
    }

    cerr << accumulate(res.begin(), res.end(), 0ll);
    return 0;
}