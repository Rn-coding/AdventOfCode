#include <algorithm>
#include <array>
#include <iostream>
#include <numeric>

int main() {
    std::array<int, 1000> count{};
    int id = 0;
    while (std::cin >> id) {
        count[id]++;
    }
    std::array<int,1000> ids{};
    std::ranges::iota(ids, 0);
    std::ranges::sort(ids, {}, [&count] (int x) {
        if (count[x] == 0)
            return 1000;
        else
            return count[x];
    });

    std::cerr << ids[0] << ' ' << ids[1] << ' ' << ids[2] << '\n';

    std::cout << ids[0] * ids[1] * ids[2];

    return 0;
}