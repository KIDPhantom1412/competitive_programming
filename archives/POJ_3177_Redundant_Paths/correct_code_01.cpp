#include <algorithm>
#include <iostream>

const int N = 5010, M = int(1e4) + 5;

int n, m;
int H[N];
struct EdgeNode {
    int v, n;
    bool isBridge;
} E[M * 2];
int idx = 1;

void add(int a, int b) {
    E[++idx] = {b, H[a], false}, H[a] = idx;
}

int ts;
int dfn[N], low[N];
int deg[N];

void dfs(int u, int fa) {
    dfn[u] = low[u] = ++ts;
    // 只跳过一条通向父节点的边，其余平行边参与更新 low。
    bool skipped = false;
    for (int i = H[u]; i; i = E[i].n) {
        int v = E[i].v;
        if (v == fa && !skipped) {
            skipped = true;
            continue;
        }
        if (!dfn[v]) {
            dfs(v, u);
            low[u] = std::min(low[u], low[v]);
            if (low[v] > dfn[u]) {
                E[i].isBridge = E[i ^ 1].isBridge = true;
                deg[u]++, deg[v]++;
            }
        } else {
            low[u] = std::min(low[u], dfn[v]);
        }
    }
}

bool vis[N];

int componentDegree(int u) {
    vis[u] = true;
    // 忽略桥，累加同一边双内各顶点关联的桥数。
    int sum = deg[u];
    for (int i = H[u]; i; i = E[i].n) {
        int v = E[i].v;
        if (!E[i].isBridge && !vis[v]) {
            sum += componentDegree(v);
        }
    }
    return sum;
}

void solve() {
    std::cin >> n >> m;
    for (int i = 0; i < m; i++) {
        int a, b;
        std::cin >> a >> b;
        add(a, b), add(b, a);
    }

    dfs(1, -1);
    int res = 0;
    for (int i = 1; i <= n; i++) {
        if (!vis[i]) {
            // 每个边双只统计一次，度数为 1 即为桥树的叶子。
            res += componentDegree(i) == 1;
        }
    }
    res = (res + 1) / 2;
    std::cout << res << '\n';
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
