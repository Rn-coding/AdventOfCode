#include <iostream>


int minRepetitions(std::string s) {

    auto checkPossible = [&s] (int x) {
        std::string rep(x, '?');
        for (int i = 0; i < s.size(); i+=x) {
            for (int j = 0; j < x; j++) {
                if (i + j >= s.size())
                    break;
                char cur = s[i+j];
                if (cur == '?')
                    continue;
                if (rep[j] == '?') {
                    rep[j] = cur;
                } else if (rep[j] != cur) {
                    return false;
                }
            }
        }
        return true;
    };

    // let min_reps be min reps needed
    for (int min_reps = 1; min_reps < s.size(); min_reps++) {
        if (checkPossible(min_reps))
            return min_reps;
    }
    return s.size();
}

int main() {
    int res = 0;
    std::string inp;
    while (std::cin >> inp) {
        int x = minRepetitions(inp);
        std::cerr << x << '\n';
        res += x;
    }
    std::cout << res;
    return 0;
}