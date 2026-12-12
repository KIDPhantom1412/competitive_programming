#include <algorithm>
#include <iostream>
#include <vector>

void solve() {
    int n, K;
    std::cin >> n >> K;
    std::vector<int> A(n);
    for (int& a : A) {
        std::cin >> a;
    }
    // 只关心出现过的数：B 中的元素自身必须是 a 中的元素，
    // 因为它的所有不超过 k 的倍数（含自身）都必须出现在 a 中。
    std::sort(A.begin(), A.end());
    A.erase(std::unique(A.begin(), A.end()), A.end());
    n = A.size();

    std::vector<bool> mark(n); // mark[i]：A[i] 已被某个已选 b 的倍数覆盖
    std::vector<int> B;
    for (int i = 0; i < n; i++) {
        if (mark[i]) {
            continue;
        }
        // 取当前未被覆盖的最小数 A[i] 作为 b
        for (int a = A[i]; a <= K; a += A[i]) {
            int j = std::lower_bound(A.begin(), A.end(), a) - A.begin();
            // b 的所有不超过 k 的正倍数都必须出现在 a 中
            if (j >= n || A[j] != a) {
                std::cout << -1 << '\n';
                return;
            }
            mark[j] = true;
        }
        B.push_back(A[i]);
    }
    std::cout << B.size() << '\n';
    for (int b : B) {
        std::cout << b << ' ';
    }
    std::cout << '\n';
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
