#include <bits/stdc++.h>
using namespace std;
using ll = int64_t;

struct Pos {
    ll x;
    ll y;
    ll z;
};

ll sq(ll x) {
    return x * x;
}

ll dist(Pos& a, Pos& b) { 
    return sq(a.x - b.x) + sq(a.y - b.y) + sq(a.z - b.z);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; cin >> n;

    vector<Pos> points(n);
    for (int i = 0; i < n; i++) {
        cin >> points[i].x >> points[i].y >> points[i].z;
    }

    vector<array<ll,3>> distpair;
    distpair.reserve(n * (n+1) / 2);
    
    for (int i = 0; i < n; i++) {
        for (int j = i+1; j < n; j++) {
            distpair.push_back({dist(points[i], points[j]), i, j});
        }
    }
    std::sort(distpair.begin(), distpair.end());

    vector<int> cur_circuit(n);
    std::iota(cur_circuit.begin(), cur_circuit.end(), 0);

    for (int i = 0; i < 1000; i++) {
        auto [d, a, b] = distpair[i];
        
        int ca = cur_circuit[a];
        int cb = cur_circuit[b];

        if (ca < cb) {
            for (auto& x: cur_circuit) {
                if (x == cb)
                    x = ca;
            }
        } else if (ca > cb) {
            for (auto& x: cur_circuit) {
                if (x == ca)
                    x = cb;
            }
        }
        
    }

    for (auto x: cur_circuit)
        cout << x << ' ';
    cout << '\n';

    std::map<ll, ll, greater<>> freq;
    for (auto x: cur_circuit) {
        freq[x]++;
    }

    for (auto[x, f]: freq) 
        cout << x << ' ' << f << '\n';

    

    ll res = 1;
    for (int i = 0; i < 3; i++) {
        auto max = freq.begin();
        for (auto it = freq.begin(); it != freq.end(); it++) {
            if (it->second > max->second)
                max = it;
        }
        res *= max->second;
        freq.erase(max);
    }

    cerr << res;

    return 0;
}