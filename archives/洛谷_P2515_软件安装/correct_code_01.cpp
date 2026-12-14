#include <algorithm>
#include <iostream>
#include <stack>
#include <vector>

void solve() {
    int n, m;
    std::cin >> n >> m;
    // V 表示体积，W 表示价值，读入顺序与题面一致。
    std::vector<int> V1(n + 1), W1(n + 1);
    for (int i = 1; i <= n; i++) {
        std::cin >> V1[i];
    }
    for (int i = 1; i <= n; i++) {
        std::cin >> W1[i];
    }
    std::vector<std::vector<int>> G1(n + 1);
    for (int i = 1; i <= n; i++) {
        int j;
        std::cin >> j;
        if (j) {
            // 从前置软件连向依赖它的软件。
            G1[j].push_back(i);
        }
    }

    // Tarjan求scc
    int ts = 0;
    std::vector<int> dfn(n + 1), low(n + 1);
    std::stack<int> stk;
    std::vector<bool> inStk(n + 1);
    int cnt = 0;
    std::vector<int> scc(n + 1);
    auto dfs1 = [&](this auto&& dfs1, int u) -> void {
        dfn[u] = low[u] = ++ts;
        stk.push(u);
        inStk[u] = true;
        for (int v : G1[u]) {
            if (!dfn[v]) {
                dfs1(v);
                low[u] = std::min(low[u], low[v]);
            } else if (inStk[v]) {
                low[u] = std::min(low[u], dfn[v]);
            }
        }

        if (low[u] == dfn[u]) {
            cnt++;
            while (true) {
                int v = stk.top();
                stk.pop();
                // 清除实际弹出节点的标记。
                inStk[v] = false;
                scc[v] = cnt;
                if (v == u) {
                    break;
                }
            }
        }
    };

    for (int i = 1; i <= n; i++) {
        if (!dfn[i]) {
            dfs1(i);
        }
    }

    // 缩点
    std::vector<int> ind(cnt + 1);
    std::vector<std::vector<int>> G2(cnt + 1);
    std::vector<int> V2(cnt + 1), W2(cnt + 1);
    for (int i = 1; i <= n; i++) {
        for (int j : G1[i]) {
            if (scc[i] != scc[j]) {
                G2[scc[i]].push_back(scc[j]);
                ind[scc[j]]++;
            }
        }
        V2[scc[i]] += V1[i];
        W2[scc[i]] += W1[i];
    }

    // 增加伪节点
    for (int i = 1; i <= cnt; i++) {
        if (ind[i] == 0) {
            G2[0].push_back(i);
        }
    }
    // 去重
    for (auto& edges : G2) {
        std::sort(edges.begin(), edges.end());
        edges.erase(std::unique(edges.begin(), edges.end()), edges.end());
    }

    // 树上背包
    // f[u][i] 表示容量不超过 i 且必选 u 时的子树最大价值。
    auto f = std::vector<std::vector<int>>(cnt + 1, std::vector<int>(m + 1));
    auto dfs2 = [&](this auto&& dfs2, int u) -> void {
        for (int j = V2[u]; j <= m; j++) {
            f[u][j] = W2[u];
        }
        for (int v : G2[u]) {
            dfs2(v);
            // 倒序合并，给 u 自身至少保留 V2[u] 的容量。
            for (int i = m; i >= V2[u]; i--) {
                for (int j = V2[v]; j <= i - V2[u]; j++) {
                    f[u][i] = std::max(f[u][i], f[v][j] + f[u][i - j]);
                }
            }
        }
    };
    dfs2(0);
    std::cout << f[0][m] << '\n';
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
