#include <bits/stdc++.h>
using namespace std;
using ll = int64_t;

int main() {
    vector<array<string,3>> shapes;
    vector<int> areas;

    for (int s = 0; s <= 5; s++) {
        string buff; cin >> buff;
        array<string, 3> shape;
        int area = 0;
        for (int l = 0; l < 3; l++) {
            cin >> shape[l];
            area += std::count(shape[l].begin(), shape[l].end(), '#');
        }
        shapes.push_back(std::move(shape));
        areas.push_back(area);
    }
    int res = 0;

    string line;
    while (cin >> line) {
        stringstream ss(line);
        char buff_x;
        int dimx, dimy;
        ss >> dimx >> buff_x >> dimy;

        int total_area = dimx * dimy;

        cout << "total area: " << total_area << '\n';

        int req_area = 0;
        int num_shape = -1;
        for (int i = 0; i <= 5; i++) {
            cin >> num_shape;
            req_area += num_shape * areas[i];
        }

        if (req_area < total_area) {
            res++;
        }
    }

    cout << res << '\n';
    return 0;
}