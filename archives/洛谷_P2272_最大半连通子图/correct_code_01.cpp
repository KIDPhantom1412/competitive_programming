#include <algorithm>
#include <iostream>
#include <queue>
#include <stack>
#include <utility>
#include <vector>

void solve() {
    int n1, m, p;
    std::cin >> n1 >> m >> p;
    std::vector<std::vector<int>> G1(n1 + 1);
    for (int i = 0; i < m; i++) {
        int a, b;
        std::cin >> a >> b;
        G1[a].push_back(b);
    }

    // Tarjan 求强连通分量
    int ts = 0;
    std::vector<int> dfn(n1 + 1), low(n1 + 1);
    std::stack<int> stk;
    std::vector<bool> inStk(n1 + 1);
    int n2 = 0;
    std::vector<int> scc(n1 + 1);
    auto dfs = [&](this auto&& dfs, int u) -> void {
        dfn[u] = low[u] = ++ts;
        stk.push(u);
        inStk[u] = true;

        for (int v : G1[u]) {
            if (!dfn[v]) {
                dfs(v);
                low[u] = std::min(low[u], low[v]);
            } else if (inStk[v]) {
                low[u] = std::min(low[u], dfn[v]);
            }
        }

        if (dfn[u] == low[u]) {
            n2++;
            while (true) {
                int v = stk.top();
                stk.pop();
                inStk[v] = false;
                scc[v] = n2;
                if (u == v) {
                    break;
                }
            }
        }
    };

    for (int i = 1; i <= n1; i++) {
        if (!dfn[i]) {
            dfs(i);
        }
    }

    // 建缩点 DAG
    std::vector<std::vector<int>> G2(n2 + 1);
    std::vector<int> ind(n2 + 1);
    std::vector<int> size(n2 + 1);
    for (int i = 1; i <= n1; i++) {
        size[scc[i]]++;
        for (int j : G1[i]) {
            if (scc[i] != scc[j]) {
                G2[scc[i]].push_back(scc[j]);
            }
        }
    }
    // 不同原边可能连接同一对 SCC，需去重，否则会重复统计半连通子图数目
    for (int i = 1; i <= n2; i++) {
        std::sort(G2[i].begin(), G2[i].end());
        G2[i].erase(std::unique(G2[i].begin(), G2[i].end()), G2[i].end());
        for (int j : G2[i]) {
            ind[j]++;
        }
    }

    // 拓扑排序 DP：f[i] = {以 i 结尾的最长链点数, 方案数}
    std::vector<std::pair<int, int>> f(n2 + 1);
    std::queue<int> Q;
    for (int i = 1; i <= n2; i++) {
        if (ind[i] == 0) {
            Q.push(i);
            f[i] = {size[i], 1};
        }
    }
    while (!Q.empty()) {
        int u = Q.front();
        Q.pop();

        for (int v : G2[u]) {
            if (f[u].first + size[v] > f[v].first) {
                f[v].first = f[u].first + size[v];
                f[v].second = f[u].second;
            } else if (f[u].first + size[v] == f[v].first) {
                f[v].second = (f[v].second + f[u].second) % p;
            }
            if (--ind[v] == 0) {
                Q.push(v);
            }
        }
    }

    int mx1 = 0, mx2 = 0;
    for (int i = 1; i <= n2; i++) {
        if (f[i].first > mx1) {
            mx1 = f[i].first;
            mx2 = f[i].second;
        } else if (f[i].first == mx1) {
            mx2 = (mx2 + f[i].second) % p;
        }
    }

    std::cout << mx1 << '\n';
    std::cout << mx2 << '\n';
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
