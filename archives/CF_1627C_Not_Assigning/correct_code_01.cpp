#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

void solve() {
    int n;
    std::cin >> n;
    // 邻接表：{邻点, 边的输入编号}
    std::vector<std::vector<std::pair<int, int>>> G(n + 1);
    for (int i = 1; i <= n - 1; i++) {
        int a, b;
        std::cin >> a >> b;
        G[a].push_back({b, i});
        G[b].push_back({a, i});
    }

    // 根必须取叶子（度数 1）：否则根落在链内部时，两棵子树的染色相位
    // 互不知情，可能同时向根返回 3，使经过根的两边和为 6（合数）。
    int root = 1;
    for (int i = 1; i <= n; i++) {
        if (G[i].size() == 1) {
            root = i;
            break;
        }
    }

    std::vector<int> edge(n); // edge[i] = 第 i 条边的权，0 表示尚未确定
    auto dfs = [&](this auto&& dfs, int u, int fa) -> bool {
        int d = u != root; // 度数 = 1(父边) + 孩子个数
        bool existsTwo = false;
        for (auto [v, idx] : G[u]) {
            if (idx == fa) {
                continue;
            }
            if (!dfs(v, idx)) {
                return false;
            }
            if (edge[idx] == 2) {
                existsTwo = true;
            }
            d++;
        }
        if (d > 2) {
            return false; // 度数 >= 3 必然无解
        }
        // 自底向上确定相位：子树返回 2 则本点另一条边填 3，否则填 2，
        // 从而整条链上 2, 3 交替出现（相邻两边和恒为 2 + 3 = 5）。
        for (auto [v, idx] : G[u]) {
            if (edge[idx] == 2 || (!existsTwo && edge[idx] == 0)) {
                edge[idx] = 2;
                existsTwo = true;
            } else {
                edge[idx] = 3;
            }
        }
        return true;
    };

    if (!dfs(root, 0)) {
        std::cout << -1 << '\n';
    } else {
        for (int i = 1; i < n; i++) {
            std::cout << edge[i] << ' ';
        }
        std::cout << '\n';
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
