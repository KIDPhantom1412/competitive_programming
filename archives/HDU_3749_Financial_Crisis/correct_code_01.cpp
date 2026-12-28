#include <algorithm>
#include <iostream>
#include <unordered_set>

const int N = 5010, M = int(1e4) + 5;

int T;
int n, m, q;

int H[N];
struct EdgeNode {
    int v, n;
} E[M * 2];
int idx;

void add(int a, int b) {
    E[++idx] = {b, H[a]}, H[a] = idx;
}

int ts;
int dfn[N], low[N];
int stk[N], top;
std::unordered_set<int> vdcc[N];
int numCC, cc[N];
int numVdcc, sizeVdcc[N];

void dfs(int u, int fa = -1) {
    cc[u] = numCC;
    dfn[u] = low[u] = ++ts;
    stk[++top] = u;
    for (int i = H[u]; i; i = E[i].n) {
        int v = E[i].v;
        if (v == fa) {
            continue;
        }
        if (!dfn[v]) {
            dfs(v, u);
            low[u] = std::min(low[u], low[v]);
            if (low[v] >= dfn[u]) {
                numVdcc++;
                // u 留在栈中，仍属于当前点双。
                vdcc[u].insert(numVdcc);
                sizeVdcc[numVdcc] = 1;
                while (true) {
                    int x = stk[top--];
                    vdcc[x].insert(numVdcc);
                    sizeVdcc[numVdcc]++;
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

void solve() {
    idx = 1;
    std::fill(H, H + n, 0);
    for (int i = 0; i < m; i++) {
        int a, b;
        std::cin >> a >> b;
        add(a, b), add(b, a);
    }

    for (int i = 0; i < n; i++) {
        vdcc[i].clear();
    }
    top = numCC = numVdcc = ts = 0;
    std::fill(dfn, dfn + n, 0);
    std::fill(low, low + n, 0);
    for (int i = 0; i < n; i++) {
        if (!dfn[i]) {
            ++numCC;
            dfs(i);
        }
    }

    std::cout << "Case " << ++T << ":" << '\n';
    while (q--) {
        int a, b;
        std::cin >> a >> b;
        if (cc[a] != cc[b]) {
            std::cout << "zero" << '\n';
            continue;
        }

        bool onSameCycle = false;
        if (vdcc[a].size() > vdcc[b].size()) {
            std::swap(a, b);
        }
        for (int c : vdcc[a]) {
            if (sizeVdcc[c] >= 3 && vdcc[b].count(c)) {
                onSameCycle = true;
                break;
            }
        }
        if (onSameCycle) {
            std::cout << "two or more" << '\n';
        } else {
            std::cout << "one" << '\n';
        }
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    while (std::cin >> n >> m >> q && n) {
        solve();
    }

    return 0;
}
