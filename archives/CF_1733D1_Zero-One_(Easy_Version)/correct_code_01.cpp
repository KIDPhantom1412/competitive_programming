#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>

void solve() {
    int n, x, y;
    std::cin >> n >> x >> y;
    std::string A, B;
    std::cin >> A >> B;

    // 统计 a 与 b 不同的位置数
    int cnt = 0;
    for (int i = 0; i < n; i++) {
        cnt += A[i] != B[i];
    }

    if (cnt % 2) {
        // 一次操作翻转两个位置，差异数奇偶性不变，奇数必然无解
        std::cout << -1 << '\n';
    } else if (cnt == 0) {
        std::cout << 0 << '\n';
    } else if (cnt > 2) {
        // 差异多于 2 个时总能两两配成非相邻对，每对代价 y
        std::cout << int64_t(cnt / 2) * y << '\n';
    } else { // cnt == 2
        int l = -1, r = -1;
        for (int i = 0; i < n; i++) {
            if (A[i] != B[i]) {
                if (l == -1) {
                    l = i;
                } else {
                    r = i;
                }
            }
        }
        if (l + 1 == r && (l >= 2 || n - r >= 2)) {
            // 两个差异相邻，且存在额外下标：直接 x 或借助额外下标做两次 y
            std::cout << std::min(x, y * 2) << '\n';
        } else if (l + 1 == r) {
            // 两个差异相邻但没有额外下标（本题 n >= 5 不会出现），只能付 x
            std::cout << x << '\n';
        } else {
            // 两个差异不相邻，一次 y 操作即可
            std::cout << y << '\n';
        }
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
