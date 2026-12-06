#include <array>
#include <cassert>
#include <iostream>
#include <queue>
#include <sstream>
#include <vector>

/*
 * Records first node to be visited by a BFS from all 4 corners
*/

int main() {
    std::vector<std::vector<int>> graph(2000);
    
    std::string line;
    while (std::getline(std::cin, line)) {
        std::istringstream ss(line);
        char buf;
        int u = 0;
        ss >> u;
        if (graph.size() <= u) {
            graph.resize(u+1);
        }
        while (ss >> buf) {
            int v;
            ss >> v;
            if (graph.size() <= v) {
                graph.resize(v+1);
            }
            graph[u].push_back(v);
            graph[v].push_back(u);
        }
    }

    std::vector<std::queue<int>> qs;
    for (int i = 0; i < graph.size(); i++) {
        // x is a corner?
        if (graph[i].size() == 2) {
            qs.push_back({});
            qs.back().push(i);
        }
    }

    assert(qs.size() == 4);

    std::vector<int> reached(graph.size());
    std::array<std::vector<int>,4> visited;
    
    for (auto& vec: visited) {
        vec.resize(graph.size());
    }

    while (true) {

        for (int corner = 0; corner < 4; corner++) {
    
            auto& q = qs[corner];
    
            if (q.empty()) {
                std::cerr << "queue " << corner+1 << " empty\n";
                exit(1);
            }
    
            auto u = q.front();
            q.pop();
    
            if (visited[corner][u])
                continue;
            visited[corner][u] = true;
    
            reached[u]++;
    
            if (reached[u] == 4) {
                std::cout << u << '\n';
                exit(0);
            }
    
            for (int v: graph[u]) {
                if (visited[corner][v])
                    continue;
                q.push(v);
            }
        }
    }

    return 0;
}