#include <iostream>

using LL = long long;

const int N = int(1e5) + 5;

int n;
int A[N];

void solve() {
    std::cin >> n;
    for (int i = 1; i <= n; i++) {
        std::cin >> A[i];
    }
    LL res = 0, suf = 0;
    // 在 i 之前切开，右侧后缀权重全体 +1，增量就是这个后缀和。
    for (int i = n; i > 1; i--) {
        suf += A[i];
        if (suf > 0) {
            res += suf;
        }
    }
    suf += A[1]; // 第一段权重固定为 1，把总和补上。
    res += suf;
    std::cout << res << '\n';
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
