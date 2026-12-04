#include <iostream>
#include <vector>
using namespace std;

const pair<int,int> direction[8] = {{0,1},{1,1},{1,0},{1,-1},{0,-1},{-1,-1},{-1,0},{-1,1}};

int main() {
    vector<string> papers;
    string inp;
    while (cin >> inp) {
        papers.push_back(inp);
    }
    int m = papers.size();
    int n = papers[0].size();
    
    int res = 0;

    int removable = true;
    while (removable) {
        removable = false;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                int adj = 0;
                if (papers[i][j] != '@')
                    continue;
                for (auto [dx, dy]: direction) {
                    int nx = i + dx;
                    int ny = j + dy;
                    if (0 <= nx && nx < m && 0 <= ny && ny < n && papers[nx][ny] == '@') {
                        adj++;
                    }
                }
                if (adj < 4) {
                    removable = true;
                    papers[i][j] = '.';
                }
                res += (adj < 4);
            }
        }
    }

    
    cout << res;

    return 0;
}