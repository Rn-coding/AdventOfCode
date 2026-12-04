#include <bits/stdc++.h>
using namespace std;
using ll = int64_t;

constexpr ll INF = (1LL << 48);
constexpr int MAX_N = 16;      // max number of machines in input is 10
using Bitmask = std::bitset<MAX_N>;

/*
inp = inp.splitlines()
print(len(inp))
for i in inp:
    lights = i[i.find("[")+1 : i.rfind("]")]
    print(len(lights), lights)
    groups = i.split()

    count = 0
    for g in groups:
        if (g.startswith('(')):
            count += 1
    print(count)
    for g in groups:
        if (g.startswith('(')):
            g = g[1:-1]
            nums = g.split(',')
            print(len(nums), end = " ")
            for toggle in nums:
                print(toggle, end = " ")
            print()

    joltage = i[i.find("{")+1 : i.rfind("}")]
    jolt_list = joltage.split(',')
    print(len(jolt_list))
    for j in jolt_list:
        print(j, end = " ")
    print('\n')
*/

ll solve() {
    int n; cin >> n;
    string lights; cin >> lights;       // never used
    
    int num_button; cin >> num_button;
    vector<Bitmask> buttons;
    
    for (int b = 0; b < num_button; b++) {
        int num_switch; cin >> num_switch;
        
        Bitmask switches;
        while (num_switch--) {
            int light; cin >> light;
            switches[light] = 1;
        }

        buttons.push_back(switches);
    }
    
    int joltage_num; cin >> joltage_num;
    assert(n == joltage_num);

    // joltage
    vector<int> joltage;
    while (joltage_num--) {
        int j; cin >> j;
        joltage.push_back(j);
    }

    auto allZeros = [] (const vector<int>& vec) {
        for (int x: vec) {
            if (x)
                return false;
        }
        return true;
    };

    map<vector<int>, ll> memo;

    auto recurse = [&] (this auto&& self, vector<int>& joltage) -> ll {
        vector<int> cpy = joltage;

        if (allZeros(joltage))
            return 0LL;

        if (auto it = memo.find(joltage); it != memo.end())
            return it->second;

        ll ans = INF;

        Bitmask target;
        for (int i = 0; i < n; i++) {
            target[i] = joltage[i] & 1;
        }
        
        // generate all possible button presses: 2^num_buttons
        for (unsigned bm = 0; bm < (1u << num_button); bm++) {
            vector<int> times_pressed(n);
            for (int b = 0; b < num_button; b++) {
                if ((bm >> b) & 1) {
                    for (int i = 0; i < n; i++) {
                        times_pressed[i] += (buttons[b][i] & 1);
                    }
                }
            }
            Bitmask toggle;
            for (int i = 0; i < n; i++) {
                toggle[i] = times_pressed[i] & 1;
            }
            if (toggle != target)
                continue;       // find a bitmask which makes target

            int num_press = std::popcount(bm);
            bool less_than_zero = false;
            for (int i = 0; i < n; i++) {
                joltage[i] -= times_pressed[i];
                if (joltage[i] < 0)
                    less_than_zero = true;
                else
                    assert((joltage[i] & 1) == 0);
                joltage[i] /= 2;
            }
            if (!less_than_zero)
                ans = std::min(ans, num_press + 2 * self(joltage));
            // restore joltage to check next button press combination
            for (int i = 0; i < n; i++) {
                joltage[i] = (joltage[i] * 2) + times_pressed[i];
            }
        }
        assert(cpy == joltage);
        return memo[joltage] = ans;
    };

    
    return recurse(joltage);
}


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll res = 0;
    int tt; cin >> tt;

    for (int tc = 1; tc <= tt; tc++) {
        cerr << "TestCase: " << tc << '\n';
        int ans = solve();
        cerr << ans << endl;
        res += ans;
    }
    
    cerr << "Final: " << res;

    
    return 0;
}