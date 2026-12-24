#include <algorithm>
#include <iostream>
#include <map>
#include <utility>
#include <vector>

void solve() {
    // m 对应题目要求的严格胜场数 x。
    int n, m;
    std::cin >> n >> m;
    std::vector<std::pair<int, int>> A(n + 1);
    for (int i = 1; i <= n; i++) {
        int a;
        std::cin >> a;
        // 排序后仍能按原下标填写答案。
        A[i] = {a, i};
    }
    std::sort(A.begin() + 1, A.end());
    std::vector<int> B(n + 1);
    // 记录 b 中每个值的剩余次数，B 随后复用为答案。
    std::map<int, int> b2cnt;
    for (int i = 1; i <= n; i++) {
        std::cin >> B[i];
        b2cnt[B[i]]++;
    }

    // 最大的 m 个 a 从小到大依次取走剩余最小的 b。
    for (int i = n - m + 1; i <= n; i++) {
        auto [val, idx] = A[i];
        if (b2cnt.begin()->first < val) {
            B[idx] = b2cnt.begin()->first;
            if (--b2cnt.begin()->second == 0) {
                b2cnt.erase(b2cnt.begin());
            }
        } else {
            std::cout << "NO" << '\n';
            return;
        }
    }

    for (int i = 1; i <= n - m; i++) {
        auto [val, idx] = A[i];
        // 非胜位置允许相等。用 map 成员函数保证对数时间查找。
        auto it = b2cnt.lower_bound(val);
        if (it != b2cnt.end()) {
            B[idx] = it->first;
            if (--it->second == 0) {
                b2cnt.erase(it);
            }
        } else {
            std::cout << "NO" << '\n';
            return;
        }
    }

    std::cout << "YES" << '\n';
    for (int i = 1; i <= n; i++) {
        std::cout << B[i] << ' ';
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
