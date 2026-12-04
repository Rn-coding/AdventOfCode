#include <bits/stdc++.h>
using namespace std;
using ll = int64_t;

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

int solve() {
    int sz;
    string lights;
    cin >> sz >> lights;

    int target = 0;
    for (char c: views::reverse(lights)) {
        target <<= 1;
        if (c == '#')
            target++;
    }

    int num_button; cin >> num_button;

    vector<int> buttons;
    while (num_button--) {
        int num_switch; cin >> num_switch;

        int toggle_bitmask = 0;
        while (num_switch--) {
            int light; cin >> light;
            toggle_bitmask |= (1 << light);
        }
        buttons.push_back(toggle_bitmask);
    }
    
    int joltage_num; cin >> joltage_num;
    assert(sz == joltage_num);

    vector<int> joltage;
    while (joltage_num--) {
        int j; cin >> j;
        joltage.push_back(j);
    }


    /* debug output
    */
    // cout << "Target: " << target << '\n';
    // cout << "Buttons: ";
    // for (int bm: buttons) {
    //     cout << bm << ' ';
    // }
    // cout << '\n';

    // run a bfs from 0
    // bitmask, preses
    queue<pair<int,int>> q;

    q.emplace(0, 0);

    // till not reached target
    while (true) {
        auto [cur, i] = q.front();
        q.pop();

        if (cur == target) 
            return i;

        for (int b: buttons) {
            q.emplace(cur ^ b, i + 1);
        }
    }
    
    return 0;
}


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll res = 0;
    int tt; cin >> tt;

    for (int tc = 1; tc <= tt; tc++) {
        cout << "TestCase: " << tc << '\n';
        int ans = solve();
        cout << ans << endl;
        res += ans;
    }
    cout << "Final: " << res;
    
    return 0;
}