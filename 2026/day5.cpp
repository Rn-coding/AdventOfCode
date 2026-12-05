#include <cassert>
#include <functional>
#include <iostream>
#include <queue>
#include <unordered_set>

int main() {    
    std::vector<std::function<int(int)>> operations;

    std::string inp;
    while (std::cin >> inp) {
        // parsing string : ASSUMES ALL ARE SINGLE DIGIT NUMBERS
        
        char cur = inp[1];
        if (cur == '*') {
            int digit = inp[2] - '0';
            operations.push_back([digit] (int x) { return x * digit; });
        }
        else if (cur == '/') {
            int digit = inp[2] - '0';
            operations.push_back([digit] (int x) { return x / digit; });
        }
        else if (cur == 'o') {
            // get octal representation
            operations.push_back([] (int x) {
                int res = 0;
                int pow = 1;
                while (x) {
                    res += pow * (x % 8);
                    x /= 8;
                    pow *= 10;
                }
                return res;
            });
        }
        else if (cur == 'b') {
            // backspace operation
            operations.push_back([] (int x) { return x / 10; });
        }
        else {
            int digit = cur - '0';
            if (inp[2] == ']') {
                operations.push_back([digit] (int x) { return x * 10 + digit; });
            } else {
                assert(inp[2 == '-']);
                int replace = inp[4] - '0';
                operations.push_back([digit, replace] (int x) {
                    int res = 0;
                    int pow = 1;
                    while (x) {
                        int d = x % 10;
                        if (d == digit) {
                            res += pow * replace;
                        } else {
                            res += pow * d;
                        }
                        pow *= 10;
                        x /= 10;
                    }
                    if (digit == 0 && x == 0) {
                        res = replace;
                    }
                    return res;
                });
            }
        }
    }

    std::unordered_set<int> visited;
    std::queue<int> q;
    q.push(0);
    visited.insert(0);

    int res = 0;

    for (int i = 0; i <= 3; i++) {
        std::queue<int> nxt;

        while (!q.empty()) {
            int cur = q.front();
            q.pop();

            std::cerr << cur << ' ';

            res += cur;

            for (auto fn: operations) {
                int num = fn(cur);
                if (!visited.contains(num)) {
                    nxt.push(num);
                    visited.insert(num);
                }
            }
        }

        q = nxt;
    }

    std::cerr << '\n';
    std::cout << res;
    return 0;
}