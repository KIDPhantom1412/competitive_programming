#include <algorithm>
#include <iostream>
#include <vector>

void solve() {
    int n, k, q;
    std::cin >> n >> k >> q;
    std::vector<int> A(n + 1);
    for (int i = 0; i < q; i++) {
        int c, l, r;
        std::cin >> c >> l >> r;
        for (int j = l; j <= r; j++) {
            // 低两位分别记录 min 和 MEX 区间的覆盖情况。
            A[j] |= c;
        }
    }

    for (int i = 1, j = 0; i <= n; i++) {
        if (A[i] == 1) {
            A[i] = k;
        } else if (A[i] == 2) {
            // 只在仅受 MEX 约束的位置推进循环。
            A[i] = j % k;
            j++;
        } else if (A[i] == 3) {
            // 交集中的值至少为 k，且不能等于 k。
            A[i] = k + 1;
        }
    }

    for (int i = 1; i <= n; i++) {
        std::cout << A[i] << ' ';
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
