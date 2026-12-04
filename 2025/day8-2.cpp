#include <bits/stdc++.h>
using namespace std;
using ll = int64_t;

const ll INF = (1LL << 60);


struct Pos {
    ll x;
    ll y;
    ll z;
};

ll sq(ll x) {
    return x * x;
}

ll distance(Pos& a, Pos& b) { 
    return sq(a.x - b.x) + sq(a.y - b.y) + sq(a.z - b.z);
}

struct Edge {
    ll v;
    ll distance;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; cin >> n;

    vector<Pos> points(n);
    for (int i = 0; i < n; i++) {
        cin >> points[i].x >> points[i].y >> points[i].z;
    }
    
    vector<vector<ll>> graph(n, vector<ll>(n));
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (i == j)
                continue;
            graph[i][j] = graph[j][i] = distance(points[i], points[j]);
        }
    }

    // distance, cur
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;
    pq.emplace(0,0);

    vector<ll> dist(n, INF);
    dist[0] = 0;
    vector<int> parent(n, -1);

    ll res = 0;
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        if (dist[u] < d)
            continue;
        
        res = points[u].x * points[parent[u]].x;
        for (int v = 0; v < n; v++) {
            if (v == u)
                continue;
            if (dist[v] > graph[u][v]) {
                parent[v] = u;
                dist[v] = graph[u][v];
                pq.push({graph[u][v], v});
            }
        }
    }

    cout << res;
    return 0;
}