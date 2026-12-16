#include <algorithm>
#include <iostream>

const int N = int(1e4) + 5, M = int(5e4);

int n, m;
int H[N];
struct EdgeNode {
    int v, n;
} E[M + 1]; // 下标 0 表示空边，实际边编号为 1 到 M。
int idx;

void add(int a, int b) {
    E[++idx] = {b, H[a]}, H[a] = idx;
}

int ts;
int dfn[N], low[N];
int stk[N], top;
bool inStk[N];
int cnt, scc[N];

void dfs(int u) {
    dfn[u] = low[u] = ++ts;
    stk[++top] = u;
    inStk[u] = true;

    for (int i = H[u]; i; i = E[i].n) {
        int v = E[i].v;
        if (!dfn[v]) {
            dfs(v);
            low[u] = std::min(low[u], low[v]);
        } else if (inStk[v]) {
            low[u] = std::min(low[u], dfn[v]);
        }
    }

    // u 是分量的根，弹出栈顶至 u 的所有顶点。
    if (dfn[u] == low[u]) {
        cnt++;
        while (true) {
            int v = stk[top--];
            inStk[v] = false;
            scc[v] = cnt;
            if (u == v) {
                break;
            }
        }
    }
}

int out[N];

void solve() {
    std::cin >> n >> m;
    for (int i = 0; i < m; i++) {
        int a, b;
        std::cin >> a >> b;
        add(a, b);
    }

    for (int i = 1; i <= n; i++) {
        if (!dfn[i]) {
            dfs(i);
        }
    }

    for (int u = 1; u <= n; u++) {
        for (int i = H[u]; i; i = E[i].n) {
            int v = E[i].v;
            // 只关心出度是否为零，跨分量的重边无需去重。
            if (scc[u] != scc[v]) {
                out[scc[u]]++;
            }
        }
    }

    int zero = 0;
    for (int i = 1; i <= cnt; i++) {
        if (out[i] == 0) {
            // 两个汇点互不可达。
            if (zero) {
                std::cout << 0 << '\n';
                return;
            }
            zero = i;
        }
    }

    int res = 0;
    for (int i = 1; i <= n; i++) {
        res += scc[i] == zero;
    }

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
