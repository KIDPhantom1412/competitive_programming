#include <algorithm>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

const int N = int(2e5) + 5;

int P[N];

int find(int x) {
    if (x != P[x]) {
        P[x] = find(P[x]);
    }
    return P[x];
}

void solve() {
    int n, K;
    std::cin >> n >> K;
    std::string s, t;
    std::cin >> s >> t;

    for (int i = 1; i <= n; i++) {
        P[i] = i;
    }
    // 建图：距离为 K 或 K+1 的两个位置连边（每个点度数不超过 4，与 K 的大小无关）
    for (int i = 1; i <= n; i++) {
        if (i + K <= n) {
            P[find(i)] = find(i + K);
        }
        if (i + K + 1 <= n) {
            P[find(i)] = find(i + K + 1);
        }
    }

    // 同一连通块内字符可任意重排，故只需逐块比较 s 与 t 的字符多重集
    std::vector<std::pair<int, char>> A, B;
    for (int i = 1; i <= n; i++) {
        A.push_back({find(i), s[i - 1]});
        B.push_back({find(i), t[i - 1]});
    }

    std::sort(A.begin(), A.end());
    std::sort(B.begin(), B.end());
    if (A == B) {
        std::cout << "YES" << '\n';
    } else {
        std::cout << "NO" << '\n';
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t = 1;
    std::cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}
