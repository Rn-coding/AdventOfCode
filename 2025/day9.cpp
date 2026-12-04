#include <bits/stdc++.h>
using namespace std;
using ll = int64_t;

struct Point {
    int x;
    int y;

    Point(int x = 0, int y = 0): x{x}, y{y} {}

    friend Point operator-(const Point& p1, const Point& p2) {
        return {p1.x - p2.x, p1.y - p2.y};
    }
    friend ll operator*(const Point& p1, const Point& p2) {
        return p1.x * p2.y - p2.x * p1.y;
    }
    friend bool operator==(const Point& p1, const Point& p2) {
        return p1.x == p2.x && p1.y == p2.y;
    }
};


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;
    vector<Point> loc(n);
    for (int i = 0; i < n; i++) {
        cin >> loc[i].x >> loc[i].y;
    }

    ll res = 0;

    for (int i = 0; i < n; i++) {
        Point a = loc[i];
        auto [x1,y1] = a;
        for (int j = i+1; j < n; j++) {
            Point c = loc[j];
            auto [x2, y2] = c;

            // Point b = {x2, y1};
            // Point d = {x1, y2};

            int minx = min(x1, x2);
            int miny = min(y1, y2);
            
            int maxx = max(x1, x2);
            int maxy = max(y1, y2);

            bool valid = true;
            for (int k = 0; k < n; k++) {
                auto [cur_x, cur_y] = loc[k];
                auto [nx, ny] = loc[(k + 1) % n];

                if (!(minx >= max(cur_x, nx) 
                    || maxx <= min(cur_x, nx) 
                    || miny >= max(cur_y, ny) 
                    || maxy <= min(cur_y, ny))) {
                    valid = false;
                    break;
                }
            }

            if (valid) {
                ll dx = abs(x2 - x1) + 1;
                ll dy = abs(y1 - y2) + 1;
                res = std::max(res, dx * dy);
            }
        }
    }

    cout << res;
    
    return 0;
}