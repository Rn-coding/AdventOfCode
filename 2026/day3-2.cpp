#include <cstdint>
#include <iostream>
#include <vector>

void countForest() {
    std::vector<std::string> forest;
    std::string input;
    while (std::cin >> input) {
        forest.emplace_back(input);
    }

    int64_t res = 0;
    for (int i = 0; i < forest.size(); i++) {
        for (int j = 0; j < forest[i].size(); j++) {
            if (forest[i][j] != '#')
                continue;

            // [i,j], [i+d,j+r], [i+d+r,j+r-d], [i+r, j-d]

            for (int r = 1; j + r < forest[i].size(); r++) {
                for (int d = 0; j - d >= 0 && i + d + r < forest.size(); d++) {
                    if (forest[i+d][j+r] == forest[i+d+r][j+r-d] && forest[i+d][j+r] == forest[i+r][j-d] && forest[i+d][j+r] == '#') {
                        res++;
                    }
                }
            }
        }
    }
    
    std::cout << res;
}

int main() {
    countForest();

    return 0;
}