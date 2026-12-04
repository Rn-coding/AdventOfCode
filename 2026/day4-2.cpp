#include <iostream>


int minRepetitions(std::string s) {
    std::cerr << s << '\n';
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
    std::string s, inp;
    while (std::cin >> inp) {
        s.append(inp);
    }
    std::cout << minRepetitions(s);
    return 0;
}