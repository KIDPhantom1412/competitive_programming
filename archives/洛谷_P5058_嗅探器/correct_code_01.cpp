#include <algorithm>
#include <iostream>
#include <print>
#include <vector>

void solve() {
    int n;
    std::cin >> n;
    std::vector<std::vector<int>> G(n + 1);
    int a, b;
    while (std::cin >> a >> b, a || b) {
        G[a].push_back(b);
        G[b].push_back(a);
    }
    std::cin >> a >> b;

    int ts = 0;
    int res = n + 1;
    std::vector<int> dfn(n + 1), low(n + 1);
    auto dfs = [&](this auto&& dfs, int u) -> bool {
        dfn[u] = low[u] = ++ts;
        // 返回以 u 为根的 DFS 子树是否包含 b。
        bool hasB = (u == b);
        for (int v : G[u]) {
            if (!dfn[v]) {
                bool flag = dfs(v);
                low[u] = std::min(low[u], low[v]);
                // 只检查包含 b 的子树能否绕过 u 到达其严格祖先。
                if (u != a && flag && low[v] >= dfn[u]) {
                    res = std::min(res, u);
                }
                hasB |= flag;
            } else {
                low[u] = std::min(low[u], dfn[v]);
            }
        }
        return hasB;
    };
    dfs(a);

    if (res == n + 1) {
        std::println("No solution");
    } else {
        std::println("{}", res);
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t = 1;
    while (t--) {
        solve();
    }

    return 0;
}
