#include <cstdint>
#include <iostream>
#include <pthread.h>
#include <utility>
#include <vector>

int64_t ps(int n) {
    return int64_t(n + 1) * n / 2;
}

void solve() {
    int n;
    int64_t m;
    std::cin >> n >> m;
    if (m < n || m > ps(n)) {
        std::cout << -1 << '\n';
        return;
    }

    // 从最大总和出发，将选中的节点 i 挂到 1 下，减少 i - 1。
    int64_t extra = ps(n) - m;
    std::vector<bool> divine(n + 1);
    for (int i = n; i > 1; i--) { // 保留节点 1，使它也能被选作根
        if (extra >= i - 1) {
            divine[i] = true;
            extra -= i - 1;
        }
    }

    if (extra) {
        std::cout << "error" << '\n';
    }

    // 未选节点中编号最大的作根，其余未选节点直接连根。
    int root = 1;
    for (int i = n; i >= 1; i--) {
        if (!divine[i]) {
            root = i;
            break;
        }
    }

    std::vector<std::pair<int, int>> res;
    for (int i = root - 1; i >= 1; i--) {
        if (!divine[i]) {
            res.push_back({root, i});
        }
    }

    for (int i = n; i > 1; i--) {
        if (divine[i]) {
            res.push_back({1, i});
        }
    }

    std::cout << root << '\n';
    for (auto [a, b] : res) {
        std::cout << a << ' ' << b << '\n';
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}
