#include <algorithm>
#include <iostream>
#include <stack>
#include <string>
#include <unordered_map>
#include <vector>

// 稳定婚姻：夫妻建「女 -> 男」边，旧情建「男 -> 女」边。
// 婚姻 i 不安全 <=> 女方 i 与男方 i 在同一个强连通分量中。
void solve() {
    int n;
    std::cin >> n;

    // 女方 i 编号为 i，男方 i 编号为 i + n
    std::unordered_map<std::string, int> id;
    std::vector<std::vector<int>> G(2 * n + 1);

    for (int i = 1; i <= n; i++) {
        std::string wife, husband;
        std::cin >> wife >> husband;
        id[wife] = i;
        id[husband] = i + n;
        G[i].push_back(i + n); // 夫妻边：女 -> 男
    }

    int m;
    std::cin >> m;
    for (int i = 1; i <= m; i++) {
        std::string wife, husband;
        std::cin >> wife >> husband;
        int u = id[wife], v = id[husband];
        G[v].push_back(u); // 旧情边：男 -> 女，与夫妻边方向相反
    }

    // Tarjan 求强连通分量
    int ts = 0, cnt = 0;
    std::vector<int> dfn(2 * n + 1), low(2 * n + 1), scc(2 * n + 1);
    std::stack<int> stk;

    auto dfs = [&](this auto&& dfs, int u) -> void {
        dfn[u] = low[u] = ++ts; // 只有 dfn 非 0 才代表「已入栈或已出栈」，故用 dfn 判重
        stk.push(u);
        for (int v : G[u]) {
            if (!dfn[v]) {
                dfs(v);
                low[u] = std::min(low[u], low[v]);
            } else if (!scc[v]) {
                low[u] = std::min(low[u], dfn[v]); // 仍在栈中才可用 dfn 更新
            }
        }

        if (dfn[u] == low[u]) {
            ++cnt;
            while (true) {
                int v = stk.top();
                stk.pop();
                scc[v] = cnt;
                if (v == u) {
                    break;
                }
            }
        }
    };

    for (int i = 1; i <= 2 * n; i++) {
        if (!dfn[i]) {
            dfs(i);
        }
    }

    for (int i = 1; i <= n; i++) {
        // 女 i 与男 i 同属一个分量，说明存在经过夫妻边 i 的交替环
        std::cout << (scc[i] == scc[i + n] ? "Unsafe" : "Safe") << '\n';
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    solve();

    return 0;
}
