#include <algorithm>
#include <iostream>
#include <unordered_set>
#include <utility>
#include <vector>

const int N = int(1e4) + 5, M = int(2e5) + 5;

int n, m;
int H[N];
struct EdgeNode {
    int v, n;
    bool isBridge;
} E[M];
int idx;

void add(int a, int b) {
    E[++idx] = {b, H[a], false}, H[a] = idx;
}

int res1, res2;

int ts;
int dfn[N], low[N];

void dfs1(int u, int fa = -1) { // 求桥，没有重边，按父节点跳过反向树边
    dfn[u] = low[u] = ++ts;
    for (int i = H[u]; i; i = E[i].n) {
        int v = E[i].v;
        if (v == fa) {
            continue;
        }
        if (!dfn[v]) {
            dfs1(v, u);
            low[u] = std::min(low[u], low[v]);

            if (low[v] > dfn[u]) {
                // idx 从 1 开始预增，正反两条边编号为 (2, 3), (4, 5), ...
                E[i].isBridge = E[i ^ 1].isBridge = true;
                res1++;
            }
        } else {
            low[u] = std::min(low[u], dfn[v]);
        }
    }
}

int stk[N], top;
std::vector<std::unordered_set<int>> vdccs;

void dfs2(int u) { // 求边双中的点双，无需记录root（不求割点）和inStk数组
    dfn[u] = low[u] = ++ts;
    stk[++top] = u;
    for (int i = H[u]; i; i = E[i].n) {
        if (E[i].isBridge) {
            continue;
        }
        int v = E[i].v;
        if (!dfn[v]) {
            dfs2(v);
            low[u] = std::min(low[u], low[v]);

            if (low[v] >= dfn[u]) {
                // 弹到 v 为止，u 留在栈中，还可能属于其他点双。
                vdccs.push_back({u});
                while (true) {
                    int x = stk[top--];
                    vdccs.back().insert(x);
                    if (x == v) {
                        break;
                    }
                }
            }
        } else {
            low[u] = std::min(low[u], dfn[v]);
        }
    }
}

std::pair<int, int>
dfs3(const std::unordered_set<int>& vdcc, int u, int fa = -1) { // 在点双中求返祖边的数量
    dfn[u] = ++ts;
    int edge = 0, back = 0;
    for (int i = H[u]; i; i = E[i].n) {
        int v = E[i].v;
        if (!vdcc.count(v) || E[i].isBridge || v == fa) {
            continue;
        }

        if (!dfn[v]) {
            // 树边只在首次发现子节点时计入。
            edge++;
            auto [a, b] = dfs3(vdcc, v, u);
            edge += a;
            back += b;
        } else if (dfn[v] < dfn[u]) {
            // 非树边只计后代指向祖先的方向。
            edge++;
            back++;
        }
    }
    return {edge, back};
}

void solve() {
    idx = 1;
    std::fill(H, H + n, 0);
    for (int i = 0; i < m; i++) {
        int a, b;
        std::cin >> a >> b;
        add(a, b), add(b, a);
    }

    res1 = res2 = 0;

    ts = 0;
    std::fill(dfn, dfn + n, 0);
    std::fill(low, low + n, 0);
    for (int i = 0; i < n; i++) { // 求桥
        if (!dfn[i]) {
            dfs1(i);
        }
    }

    ts = 0;
    std::fill(dfn, dfn + n, 0);
    std::fill(low, low + n, 0);
    top = 0;
    vdccs.clear();
    for (int i = 0; i < n; i++) { // 求边双中的点双
        if (!dfn[i]) {
            dfs2(i);
        }
    }

    ts = 0;
    for (const auto& vdcc : vdccs) {
        // 割点可被多个点双共用，每次重新标记当前点双的访问状态。
        for (int v : vdcc) {
            dfn[v] = 0;
        }
        auto [a, b] = dfs3(vdcc, *vdcc.begin());
        // a 是边数，b 是返祖边数。至少两条返祖边时，整个点双的边都冲突。
        if (b >= 2) {
            res2 += a;
        }
    }

    std::cout << res1 << ' ' << res2 << '\n';
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    while (std::cin >> n >> m, n || m) {
        solve();
    }

    return 0;
}
