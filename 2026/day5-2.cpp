#include <cassert>
#include <functional>
#include <iostream>

int visited[10000];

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
                assert(inp[2] == '-');
                int replace = inp[4] - '0';
                operations.push_back([digit, replace] (int x) {
                    if (digit == 0 && x == 0) {
                        return replace;
                    }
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
                    return res;
                });
            }
        }
    }


    int res = 0;
    auto dfs = [&] (this auto&& self, int cur) {
        if (cur > 9999)
            return;
        if (visited[cur])
            return;
        res += cur;
        visited[cur] = true;
        for (auto fn: operations) {
            self(fn(cur));
        }
    };
    
    dfs(0);
    std::cout << res;
    return 0;
}