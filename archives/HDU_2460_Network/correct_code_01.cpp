#include <algorithm>
#include <iostream>
#include <utility>

const int N = int(1e5) + 5, M = int(2e5) + 5;

int T;
int n, m;

int H[N];
struct EdgeNode {
    int v, n;
    bool isBridge;
} E[M * 2];
int idx;

void add(int a, int b) {
    E[++idx] = {b, H[a], false}, H[a] = idx;
}

int ts;
int dfn[N], low[N];

void dfs1(int u, int fa = -1) {
    dfn[u] = low[u] = ++ts;
    bool skipped = false;
    for (int i = H[u]; i; i = E[i].n) {
        int v = E[i].v;
        // 只跳过一条回父节点的边，平行边仍能降低 low。
        if (v == fa && !skipped) {
            skipped = true;
            continue;
        }
        if (!dfn[v]) {
            dfs1(v, u);
            low[u] = std::min(low[u], low[v]);
            // 子树无法绕回 u 或其祖先，标记这条桥的两个方向。
            if (low[v] > dfn[u]) {
                E[i].isBridge = E[i ^ 1].isBridge = true;
            }
        } else {
            low[u] = std::min(low[u], dfn[v]);
        }
    }
}

int numEdcc, edcc[N];

void dfs2(int u) {
    edcc[u] = numEdcc;
    for (int i = H[u]; i; i = E[i].n) {
        int v = E[i].v;
        // 不跨桥，且同一边双内可能有环。
        if (edcc[v] || E[i].isBridge) {
            continue;
        }
        dfs2(v);
    }
}

int deg[N], fat[N], dep[N];

void dfs3(int u) {
    dfn[u] = ++ts;
    int a = edcc[u];
    for (int i = H[u]; i; i = E[i].n) {
        int v = E[i].v;
        if (dfn[v]) {
            continue;
        }
        // 从根首次跨过桥时，顺便确定缩点树上的父子关系。
        if (E[i].isBridge) {
            int b = edcc[v];
            deg[a]++, deg[b]++;
            fat[b] = a;
            dep[b] = dep[a] + 1;
        }
        dfs3(v);
    }
}

int P[N];

int find(int x) {
    if (x != P[x]) {
        P[x] = find(P[x]);
    }
    return P[x];
}

void solve() {
    // 边号从 2 开始，同一条无向边的两个编号异或 1 互换。
    idx = 1;
    std::fill_n(H + 1, n, 0);
    for (int i = 0; i < m; i++) {
        int a, b;
        std::cin >> a >> b;
        add(a, b), add(b, a);
    }

    // Tarjan求桥
    ts = 0;
    std::fill_n(dfn + 1, n, 0);
    std::fill_n(low + 1, n, 0);
    dfs1(1);

    // 缩点
    numEdcc = 0;
    std::fill_n(edcc + 1, n, 0);
    for (int i = 1; i <= n; i++) {
        if (!edcc[i]) {
            numEdcc++;
            dfs2(i);
        }
    }
    ts = 0;
    std::fill_n(dfn + 1, n, 0);
    std::fill_n(deg + 1, numEdcc, 0);
    fat[1] = dep[1] = 0;
    dfs3(1);

    std::cout << "Case " << ++T << ":" << '\n';
    for (int i = 1; i <= numEdcc; i++) {
        P[i] = i;
    }
    int res = numEdcc - 1;
    int q;
    std::cin >> q;
    while (q--) {
        int a, b;
        std::cin >> a >> b;
        // edcc 只记录初始分量，查询前先定位当前分量。
        a = find(edcc[a]), b = find(edcc[b]);
        // 朴素LCA
        while (a != b) {
            if (dep[a] < dep[b]) {
                std::swap(a, b);
            }
            // 收缩较深代表元的父边，让合并后的代表元始终位于最高点。
            P[a] = find(fat[a]);
            a = P[a];
            res--;
        }
        std::cout << res << '\n';
    }
    std::cout << '\n';
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    while (std::cin >> n >> m, n || m) {
        solve();
    }

    return 0;
}
