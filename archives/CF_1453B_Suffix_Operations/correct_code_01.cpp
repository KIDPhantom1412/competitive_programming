#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <vector>

void solve() {
    int n;
    std::cin >> n;
    std::vector<int> A(n + 1);
    for (int i = 1; i <= n; i++) {
        std::cin >> A[i];
    }

    // res：不改元素时的总代价，即所有相邻差分绝对值之和
    int64_t res = 0;
    // discount：修改一个元素能节省的最大操作次数（不改则为 0）
    int discount = 0;
    for (int i = n; i >= 1; i--) {
        if (i > 1) {
            res += std::abs(A[i] - A[i - 1]);
        }
        if (i == n) {
            // 尾元素只影响差分 d_{n-1}，可直接消去
            discount = std::max(discount, std::abs(A[i] - A[i - 1]));
        } else if (i > 1) {
            // 内部元素 a_i：原本贡献 |a_i-a_{i-1}|+|a_{i+1}-a_i|，
            // 改后可降到 |a_{i+1}-a_{i-1}|，节省量如下
            discount = std::max(discount,
                                std::abs(A[i + 1] - A[i]) + std::abs(A[i] - A[i - 1]) -
                                    std::abs(A[i + 1] - A[i - 1]));
        } else {
            // 首元素只影响差分 d_1，可直接消去
            discount = std::max(discount, std::abs(A[i + 1] - A[i]));
        }
    }
    res -= discount;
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
