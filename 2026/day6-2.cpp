#include <array>
#include <cassert>
#include <iostream>
#include <queue>
#include <sstream>
#include <vector>


/*
 * find the corners
 * for each pair of adjacent corners:
    assume first as 0,0
    second coordinate as 0,N
    compute coordinates for 1,2,3,2026
   If specified coordinates (given in question) - calculated is same for All -> Orientation correct
    else choose another adjacent pair
   answer is coordinates for 2026 + Delta
*/

const int MAX_N = 2026 + 1;
std::array<std::vector<int>, MAX_N> graph;

int findDistance(int src, int dest) {
    if (src == dest)
        return 0;

    std::queue<std::pair<int,int>> q;
    q.push({src, 0});

    std::array<bool, MAX_N> visited{}; 
    visited[src] = true;

    while (!q.empty()) {
        auto [cur, dist] = q.front();
        q.pop();

        for (int v: graph[cur]) {
            if (v == dest)
                return dist + 1;
            if (visited[v])
                continue;
            q.push({v, dist + 1});
            visited[v] = true;
        }
    }
    
    // unreachable node
    return -1;
}

// c1 and c2 must not be opposite ends
std::pair<int,int> findCoords(int node_to_find_coord, int c1, int c2) {
    int d1 = findDistance(node_to_find_coord, c1);
    int d2 = findDistance(node_to_find_coord, c2);

    int dist = findDistance(c1, c2);
    // x + y = d1
    // x + (dist - y) = d2
    int x = (d1 + d2 - dist) / 2;
    int y = d1 - x;
    return {x, y};
}

// helper: find distance between each corner - cannot compute coordinates with opposite end corners
void findCornerDistance(const std::vector<int>& corners) {
    std::cerr << "Distances\n";
    for (int i = 0; i < corners.size(); i++) {
        int u = corners[i];
        for (int j = i+1; j < corners.size(); j++) {
            int v = corners[j];
            std::cerr << u << ", " << v << ": " << findDistance(u, v) << '\n';
        }
    }
    std::cerr << "\n";
}

int main() {

    std::string line;
    while (std::getline(std::cin, line)) {
        std::istringstream ss(line);
        char buf;
        int u = 0;
        ss >> u;
        while (ss >> buf) {
            int v;
            ss >> v;
            graph[u].push_back(v);
            graph[v].push_back(u);
        }
    }

    // find Corners
    std::cerr << "Corners: ";
    std::vector<int> corners;
    for (int i = 0; i < graph.size(); i++) {
        if (graph[i].size() == 2) {
            std::cerr << i << ' ';
            corners.push_back(i);
        }
    }
    std::cerr << "\n";

    // findCornerDistance(corners);

    for (int i = 0; i < corners.size(); i++) {
        int u = corners[i];
        for (int j = i+1; j < corners.size(); j++) {
            int v = corners[j];
            if (findDistance(u, v) == 80)
                continue;

            std::cerr << "Points: " << u << ',' << v << "\n";
            for (int node: {1, 2, 3, 2026}) {
                auto [x,y] = findCoords(node, u, v);
                std::cout << node << ": " << x << ',' << y << '\n';

                if (node == 1) {
                    std::cerr << node << ": " << 47-x << ',' << 30-y << '\n';
                } else if (node == 2) {
                    std::cerr << node << ": " << 29-x << ',' << 59-y << '\n';
                } else if (node == 3) {
                    std::cerr << node << ": " << 56-x << ',' << 35-y << '\n';
                }
            }
            std::cerr << "\n";
        }
    }

    return 0;
}
