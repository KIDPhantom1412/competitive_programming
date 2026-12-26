#include <algorithm>
#include <iostream>
#include <set>
#include <vector>

void solve() {
    int n;
    std::cin >> n;
    std::vector<int> P(n + 1);
    int res = 0;
    std::set<int> S;
    for (int i = 1; i <= n; i++) {
        S.insert(i);
    }
    if (n % 2) {
        res = n;
        P[n] = n;
        P[n - 1] = n - 1;
        P[n - 2] = 1;
        // (k | 3) & 1 恒为 1，补上 n - 1 缺少的最低位。
        P[n - 3] = 3;
    } else {
        int m = 0;
        while ((1 << (m + 1)) <= n) {
            m++;
        }
        // 2^m 是 n 的最高位，最后一次或运算负责置这一位。
        res = (1 << (m + 1)) - 1;
        P[n] = 1 << m;
        P[n - 1] = P[n] - 1;
        P[n - 2] = P[n - 1] - 1;
        P[n - 3] = 1;
        // (k | 5) & 1 恒为 1，且 5 与末尾三个数均不同。
        P[n - 4] = 5;
    }
    // n 为奇数时 P[n - 4] 仍为 0，从集合中删除 0 没有影响。
    for (int i = n - 4; i <= n; i++) {
        S.erase(P[i]);
    }
    int i = 1;
    for (int v : S) {
        P[i++] = v;
    }
    std::cout << res << '\n';
    for (i = 1; i <= n; i++) {
        std::cout << P[i] << ' ';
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
