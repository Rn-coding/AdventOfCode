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

            for (int k = 1; k + i < forest.size() && k + j < forest[i].size(); k++) {
                if (forest[i][k+j] == forest[i+k][j] && forest[i+k][j] == forest[i+k][j+k] && forest[i+k][j+k] == '#') {
                    res++;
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