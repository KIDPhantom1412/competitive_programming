#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

void solve() {
    int n;
    std::cin >> n;
    std::string s;
    std::cin >> s;
    // 按下标递增记录所有左括号的位置。
    std::vector<int> cb;
    for (int i = 0; i < n; i++) {
        if (s[i] == '(') {
            cb.push_back(i);
        }
    }

    int res = -1;
    for (int i = 0; i < n; i++) {
        if (s[i] == ')') {
            // 让 i 成为首个不同位置，找到能移到这里的最早左括号。
            auto it = std::upper_bound(cb.begin(), cb.end(), i);
            // 跳过 d = *it - i 个右括号后，还需在该左括号之后删去 d 个左括号。
            if (it != cb.end() && cb.end() - it - 1 >= *it - i) {
                res = std::max(res, n - (*it - i) * 2);
            }
        }
    }
    std::cout << res << '\n';
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t = 1;
    std::cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}
