#include <iostream>
#include <map>

constexpr std::string order = "oygbvr";

int main() {
    std::string colors;
    std::cin >> colors;

    std::map<char, int> count;
    for (char c: colors) {
        count[c]++;
    }

    int distance = 0;
    int waypoint = 5;      // color red - when written as oygbvr
    // go in descending order - r, then v, then b ... to maximise distance

    int jump = 6;

    while (waypoint >= 0) {
        char current = order[waypoint];

        if (count[current] == 0) {
            jump--;
        } else {
            distance += order.size() * (count[current] - 1) + jump;
            jump = 5;
        }
        
        waypoint--;

        std::cerr << distance << ' ';
    }

    std::cout << distance << '\n';

    return 0;
}