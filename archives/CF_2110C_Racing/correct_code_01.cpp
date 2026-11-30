#include <algorithm>
#include <iostream>
#include <stack>
#include <vector>

void solve() {
    int n;
    std::cin >> n;
    std::vector<int> delta(n + 1);
    for (int i = 1; i <= n; i++) {
        std::cin >> delta[i];
    }
    std::vector<int> L(n + 1), R(n + 1);
    for (int i = 1; i <= n; i++) {
        std::cin >> L[i] >> R[i];
    }

    int low = 0;
    std::stack<int> pending;
    for (int i = 1; i <= n; i++) {
        if (delta[i] != -1) {
            low += delta[i];
        } else {
            pending.push(i);
        }

        // 最低高度不足：把最近的未知项设为 1，low 增加而最高高度不变。
        while (low < L[i]) {
            if (pending.empty()) {
                std::cout << -1 << '\n';
                return;
            }
            delta[pending.top()] = 1;
            pending.pop();
            low++;
        }

        // 最高高度超限：把最近的未知项设为 0，最高高度降低而 low 不变。
        while (low + int(pending.size()) > R[i]) {
            if (pending.empty()) {
                std::cout << -1 << '\n';
                return;
            }
            delta[pending.top()] = 0;
            pending.pop();
        }
    }

    for (int i = 1; i <= n; i++) {
        // 尚未确定的未知项全部补 0。
        std::cout << std::max(0, delta[i]) << ' ';
    }
    std::cout << '\n';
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
