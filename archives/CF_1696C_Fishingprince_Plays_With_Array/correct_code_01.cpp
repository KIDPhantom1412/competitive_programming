#include <algorithm>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

void solve() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::pair<int, int64_t>> A(n + 1);
    for (int i = 1; i <= n; i++) {
        int a;
        std::cin >> a;
        A[i] = {a, 1};
    }
    int K;
    std::cin >> K;
    std::vector<std::pair<int, int64_t>> B(K + 1);
    for (int i = 1; i <= K; i++) {
        int b;
        std::cin >> b;
        B[i] = {b, 1};
    }

    int cnt = 0;
    for (int i = 1; i <= n; i++) {
        auto [a, c] = A[i];
        // 每拆一层，单个元素的值除以 m，份数乘以 m。
        while (a % m == 0) {
            a /= m;
            c *= m;
        }
        // 只合并相邻同值段。下标 0 的哨兵值为 0，与正数不会相等。
        if (a == A[cnt].first) {
            A[cnt].second += c;
        } else {
            A[++cnt] = {a, c};
        }
    }
    A.resize(cnt + 1);

    // 对 B 做相同的原地压缩，再逐段比较值和份数。
    cnt = 0;
    for (int i = 1; i <= K; i++) {
        auto [b, c] = B[i];
        while (b % m == 0) {
            b /= m;
            c *= m;
        }
        if (b == B[cnt].first) {
            B[cnt].second += c;
        } else {
            B[++cnt] = {b, c};
        }
    }
    B.resize(cnt + 1);

    if (A == B) {
        std::cout << "Yes" << '\n';
    } else {
        std::cout << "No" << '\n';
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
