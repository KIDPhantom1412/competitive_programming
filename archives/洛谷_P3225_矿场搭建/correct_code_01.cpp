#include <algorithm>
#include <cstdint>
#include <iostream>
#include <print>
#include <stack>
#include <vector>

const int N = 1010;

int T;
int m;

void solve() {
    int n = 0;
    std::vector<std::vector<int>> G(N);
    for (int i = 0; i < m; i++) {
        int a, b;
        std::cin >> a >> b;
        G[a].push_back(b);
        G[b].push_back(a);
        n = std::max({n, a, b}); // 顶点编号不连续，用出现过的最大编号作为边界
    }
    G.resize(n + 1);

    int root;
    int ts = 0;
    std::vector<int> low(n + 1), dfn(n + 1);
    std::stack<int> stk;
    std::vector<bool> inStk(n + 1);
    std::vector<bool> cut(n + 1); // 是否为割点
    std::vector<std::vector<int>> vdcc;
    auto dfs = [&](this auto&& dfs, int u) -> void {
        dfn[u] = low[u] = ++ts;
        stk.push(u);
        inStk[u] = true;
        int child = 0; // 搜索树上满足 low[v] >= dfn[u] 的儿子个数
        for (int v : G[u]) {
            if (!dfn[v]) {
                dfs(v);
                low[u] = std::min(low[u], low[v]);
                if (low[v] >= dfn[u]) {
                    child++;
                    // 非根节点：只要有一个儿子无法绕过 u，u 就是割点
                    // 根节点：至少两个这样的儿子才是割点
                    if (u != root || child >= 2) {
                        cut[u] = true;
                    }
                    // 弹栈取出一个点双连通分量，u 本身留在栈中（可能属于多个点双）
                    vdcc.push_back({u});
                    while (true) {
                        int x = stk.top();
                        stk.pop();
                        inStk[x] = false;
                        vdcc.back().push_back(x);
                        if (x == v) {
                            break;
                        }
                    }
                }
            } else if (inStk[v]) {
                // 返祖边：用 dfn[v] 更新，不能把 v 子树里的时间戳带上来
                low[u] = std::min(low[u], dfn[v]);
            }
        }
    };

    for (int i = 1; i <= n; i++) {
        if (!dfn[i]) {
            root = i;
            dfs(root);
        }
    }

    uint64_t res1 = 0, res2 = 1;
    for (const auto& vertices : vdcc) {
        int cnt = 0; // 该点双内割点的个数
        for (const auto& v : vertices) {
            cnt += cut[v];
        }
        if (cnt == 0) {
            // 整个连通分量没有割点：需要 2 个出口，从 s 个点里任选两个
            res1 += 2;
            res2 *= vertices.size() * (vertices.size() - 1) / 2;
        } else if (cnt == 1) {
            // 只连着一个割点：需要 1 个出口，放在除割点外的任意点
            res1++;
            res2 *= (vertices.size() - 1);
        }
        // cnt >= 2：可以经由割点逃到别的点双，不需要出口
    }
    std::println("Case {}: {} {}", ++T, res1, res2);
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    while (std::cin >> m, m) {
        solve();
    }

    return 0;
}
