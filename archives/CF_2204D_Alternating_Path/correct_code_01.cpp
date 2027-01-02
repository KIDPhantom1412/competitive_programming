#include <algorithm>
#include <iostream>
#include <vector>

void solve() {
    int n, m;
    std::cin >> n >> m;
    // 邻接表，点编号 1 ~ n
    std::vector<std::vector<int>> G(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b;
        std::cin >> a >> b;
        G[a].push_back(b);
        G[b].push_back(a);
    }

    // color[u] = 0 表示未染色，1 / 2 为二分图两侧
    std::vector<int> color(n + 1);
    // cnt[c] = 当前分量中颜色为 c 的点数
    std::vector<int> cnt(3);
    // 用 ok 标志代替提前返回：必须把整个分量染完，
    // 否则未染色的点会被外层循环当成新分量重复计数
    auto dfs = [&](this auto&& dfs, int u, int c, bool& ok) -> void {
        color[u] = c;
        cnt[c]++;
        for (int v : G[u]) {
            if (!color[v]) {
                dfs(v, 3 - c, ok);
            } else if (color[v] != 3 - c) {
                // 出现奇环：该分量非二分，贡献为 0
                ok = false;
            }
        }
    };

    int res = 0;
    for (int i = 1; i <= n; i++) {
        if (!color[i]) {
            std::fill(cnt.begin(), cnt.end(), 0);
            bool ok = true;
            dfs(i, 1, ok);
            // 二分分量：把边全部从点数多的一侧定向到另一侧，该侧所有点都美丽；
            // 非二分分量：任何点都不可能美丽（孤立点贡献 1，恰好也符合 max(cnt[1], cnt[2])）
            if (ok) {
                res += std::max(cnt[1], cnt[2]);
            }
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
