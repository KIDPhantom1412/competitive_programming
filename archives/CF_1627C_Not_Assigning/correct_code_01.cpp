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

    // 度数 > 2 必然无解；否则树是一条链，顺手记下一个叶子作为染色起点
    int root = 1;
    for (int i = 1; i <= n; i++) {
        if (G[i].size() > 2) {
            std::cout << -1 << '\n';
            return;
        } else if (G[i].size() == 1) {
            root = i;
        }
    }

    std::vector<int> edge(n); // edge[i] = 第 i 条边的权；edge[0] 不用，作哨兵
    auto color = [&](this auto&& color, int u, int fa) -> void {
        for (auto [v, idx] : G[u]) {
            if (idx == fa) {
                continue;
            }
            // 按父边的值交替：父边不是 2 就填 2，否则填 3。
            // 起点 fa = 0，edge[0] = 0 作哨兵，故第一条边填 2。
            edge[idx] = edge[fa] != 2 ? 2 : 3;
            color(v, idx);
        }
    };
    color(root, 0);
    for (int i = 1; i <= n - 1; i++) {
        std::cout << edge[i] << ' ';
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
