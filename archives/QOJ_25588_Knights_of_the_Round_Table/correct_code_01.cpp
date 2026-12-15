#include <algorithm>
#include <iostream>
#include <stack>
#include <unordered_set>
#include <utility>
#include <vector>

void solve(int n, int m) {
    std::vector<std::unordered_set<int>> dislike(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b;
        std::cin >> a >> b;
        if (a > b) {
            std::swap(a, b);
        }
        dislike[a].insert(b);
    }
    std::vector<std::vector<int>> G(n + 1); // 补图，边表示两人可以相邻
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j < i; j++) {
            if (!dislike[j].count(i)) {
                G[i].push_back(j);
                G[j].push_back(i);
            }
        }
    }

    int ts = 0;
    std::vector<int> low(n + 1), dfn(n + 1);
    std::stack<int> stk;
    std::vector<bool> inStk(n + 1);
    std::vector<std::unordered_set<int>> vdccs;
    auto dfs1 = [&](this auto&& dfs1, int u) -> void {
        low[u] = dfn[u] = ++ts;
        stk.push(u);
        inStk[u] = true;
        for (int v : G[u]) {
            if (!dfn[v]) {
                dfs1(v);
                low[u] = std::min(low[u], low[v]);
                if (low[v] >= dfn[u]) {
                    // 弹到 v 为止，保留 u 供其他点双共用。
                    vdccs.push_back({u});
                    while (true) {
                        int x = stk.top();
                        stk.pop();
                        inStk[x] = false;
                        vdccs.back().insert(x);
                        if (x == v) {
                            break;
                        }
                    }
                }
            } else if (inStk[v]) {
                low[u] = std::min(low[u], dfn[v]);
            }
        }
    };

    for (int i = 1; i <= n; i++) {
        if (!dfn[i]) {
            dfs1(i);
        }
    }

    std::vector<int> color(n + 1); // 二分图染色法判简单奇环
    auto dfs2 = [&](this auto&& dfs2, const std::unordered_set<int>& vdcc, int u) -> bool {
        for (int v : G[u]) {
            if (!vdcc.count(v)) {
                continue;
            }

            if (color[v]) {
                if (color[u] == color[v]) { // 染色失败返回false
                    return false;
                }
            } else {
                color[v] = color[u] == 1 ? 2 : 1;
                if (!dfs2(vdcc, v)) {
                    return false;
                }
            }
        }
        return true;
    };

    std::unordered_set<int> res;
    for (const auto& vdcc : vdccs) {
        // 割点可能已有颜色，每个点双独立染色。
        for (int u : vdcc) {
            color[u] = 0;
        }
        int start = *vdcc.begin();
        color[start] = 1;
        if (int(vdcc.size()) > 1 && !dfs2(vdcc, start)) {
            // 非二分点双中的每个顶点都能参加至少一场会议。
            res.insert(vdcc.begin(), vdcc.end());
        }
    }

    std::cout << n - int(res.size()) << '\n';
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    while (std::cin >> n >> m && (n || m)) {
        solve(n, m);
    }

    return 0;
}
