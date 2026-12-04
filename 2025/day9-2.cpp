#include <bits/stdc++.h>
using namespace std;
using ll = int64_t;

struct Point {
    int x;
    int y;

    Point(int x = 0, int y = 0): x{x}, y{y} {}

};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; cin >> n;
    vector<Point> loc(n);
    unordered_set<int> vals;

    for (int i = 0; i < n; i++) {
        cin >> loc[i].x >> loc[i].y;
        vals.insert(loc[i].x);
        vals.insert(loc[i].y);
    }
    // Coordinate Compression
    unordered_map<int, int> compress;
    vector<int> convert;
    int idx = 0;
    for (auto x: vals) {
        convert.push_back(x);
        compress[x] = idx;
        idx += 2;
    }

    for (auto& [x, y]: loc) {
        x = compress[x];
        y = compress[y];

        // cout << x << ' ' << y << '\n';
    }
    // cout << '\n';

    // for (auto [x, y]: loc) {
    //     cout << convert[x / 2] << ' ' << convert[y / 2] << '\n';
    // }

    // auto onSegment = [&] (int x, int y) {
    //     for (int i = 0; i < n; i++) {
    //         auto [a1,b1] = loc[i];
    //         auto [a2,b2] = loc[(i + 1) % n];
    //         if (a1 == a2 && a2 == x) {
    //             if (min(b1,b2) <= y && y <= max(b1, b2))
    //                 return true;
    //         }
    //         if (b1 == b2 && b2 == y) {
    //             if (min(a1, a2) <= x && x <= max(a1, a2))
    //                 return true;
    //         }
    //     }
    //     return false;
    // };

    // auto isInside = [&] (int x, int y) {
    //     if (onSegment(x, y))
    //         return true;

    //     bool in = 0;

    //     // check how many intersections on right
    //     for (int i = 0; i < n; i++) {
    //         auto [a1,b1] = loc[i];
    //         auto [a2,b2] = loc[(i + 1) % n];

    //         if (a1 != a2)
    //             continue;

    //         if (a1 <= x) 
    //             continue;
            
    //         if (min(b1, b2) < y && y <= max(b1, b2)) {
    //             in = !in;
    //         }
    //     }
        
    //     return in;
    // };


    // ll res = 0;
    // string ans;
    
    // for (int i = 0; i < n; i++) {
    //     Point a = loc[i];
    //     auto [x1,y1] = a;
    //     for (int j = i + 1; j < n; j++) {
    //         Point c = loc[j];
    //         auto [x2, y2] = c;

    //         bool valid = 1;

    //         for (int x = min(x1, x2); x <= max(x1, x2); x++) {
    //             for (int y = min(y1, y2); y <= max(y1, y2); y++) {
    //                 if (!isInside(x, y)) {
    //                     valid = false;
    //                     break;
    //                 }
    //             }
    //             if (!valid)
    //                 break;
    //         }

    //         if (valid) {
    //             ll dx = abs(convert[x2] - convert[x1]) + 1;
    //             ll dy = abs(convert[y1] - convert[y2]) + 1;

    //             stringstream ss;
    //             if (dx * dy > res) {
    //                 ss << "(" << convert[x1] << ",-" << convert[y1] << ") (" << convert[x2] << ",-" << convert[y2] << ")\n";
    //                 ans = ss.str();
    //             }
    //             res = std::max(res, dx * dy);
    //         }

    //     }
    // }
    // cout << ans;
    // cout << res;


    
    return 0;
}