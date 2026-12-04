#include <iostream>


constexpr std::string order = "roygbv";

int main() {
    std::string colors;
    std::cin >> colors;

    int distance = 0;
    int cur = 0;
    for (char c: colors) {
        int travel = order.find(c) - cur;
        if (travel <= 0) {
            travel += order.size();
        }
        distance += travel;
        cur = order.find(c);
        std::cerr << distance << ' ';
    }

    std::cout << distance << '\n';

    return 0;
}