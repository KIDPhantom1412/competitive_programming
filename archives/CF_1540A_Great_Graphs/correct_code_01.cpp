#include <algorithm>
#include <cstdint>
#include <iostream>
#include <vector>

void solve() {
    int n;
    std::cin >> n;
    std::vector<int> dist(n + 1);
    for (int i = 1; i <= n; i++) {
        std::cin >> dist[i];
    }

    std::sort(dist.begin() + 1, dist.end());

    // 对每个 i，累加所有 j < i 的 (d[j] - d[i])，即 s[i - 1] - (i - 1) * d[i]
    int64_t res = 0, sum = 0;
    for (int i = 1; i <= n; i++) {
        res += sum - int64_t(i - 1) * dist[i];
        sum += dist[i];
    }
    // 正权边总和至少是 max(d)，一条 1 -> 最大点的边即可达到
    res += dist[n];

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
