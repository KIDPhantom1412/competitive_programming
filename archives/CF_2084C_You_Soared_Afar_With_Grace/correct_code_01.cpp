#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

void solve() {
    int n;
    std::cin >> n;
    std::vector<int> A(n + 1), B(n + 1);
    for (int i = 1; i <= n; i++) {
        std::cin >> A[i];
    }
    for (int i = 1; i <= n; i++) {
        std::cin >> B[i];
    }
    // 只反转存储顺序：原第 i 列现在是 (A[n + 1 - i], B[i])。
    std::reverse(A.begin() + 1, A.end());
    std::vector<std::pair<int, int>> res;
    std::vector<int> pos(n + 1);
    for (int i = 1; i <= n; i++) {
        pos[A[i]] = i;
    }
    auto swap = [&](int i, int j) -> void {
        // 先用旧值更新逆映射；B 和输出操作都使用原排列的下标。
        std::swap(pos[A[i]], pos[A[j]]);
        std::swap(A[i], A[j]);
        std::swap(B[n + 1 - i], B[n + 1 - j]);
        res.push_back({n + 1 - j, n + 1 - i});
    };

    int mid = (n + 1) / 2;
    // 奇数长度的中心只能放上下相等的列。
    if (n % 2 && A[mid] != B[mid]) {
        for (int i = 1; i <= n; i++) {
            if (A[i] == B[n + 1 - i]) {
                swap(i, mid);
                break;
            }
        }
        if (res.empty()) {
            std::cout << -1 << '\n';
            return;
        }
    }

    for (int i = 1; i <= mid; i++) {
        if (A[i] == B[i]) {
            continue;
        }

        // 固定原第 i 列，把上方值为 B[i] 的列移到它的镜像位置。
        int j = pos[B[i]];
        if (j == n + 1 - i) {
            // 找到的是第 i 列自身，但非中心位置不能与自己配对。
            std::cout << -1 << '\n';
            return;
        }
        swap(i, j);
    }

    // 贪心只直接匹配了左半边，另一方向的等式也必须成立。
    if (A == B) {
        std::cout << res.size() << '\n';
        for (auto [a, b] : res) {
            std::cout << a << ' ' << b << '\n';
        }
    } else {
        std::cout << -1 << '\n';
    }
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
