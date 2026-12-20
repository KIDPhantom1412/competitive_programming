#include <algorithm>
#include <iostream>
#include <vector>

void solve() {
    int n;
    std::cin >> n;
    std::vector<int> A(n);
    for (int& a : A) {
        std::cin >> a;
    }
    std::sort(A.begin(), A.end());
    int res = 0;
    for (int i = 0; i < n; ++i) { // 枚举 w2
        // 形态一：袋2 取前缀，两侧袋子分别靠近 A[i+1] 与 A[n-1]
        if (i + 1 < n) {
            res = std::max(res, (A[i + 1] - A[i]) + (A[n - 1] - A[i]));
        }
        // 形态二：袋2 取后缀，两侧袋子分别靠近 A[i-1] 与 A[0]
        if (i - 1 >= 0) {
            res = std::max(res, (A[i] - A[i - 1]) + (A[i] - A[0]));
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
