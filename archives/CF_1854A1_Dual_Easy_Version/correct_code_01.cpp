#include <iostream>
#include <utility>
#include <vector>

void solve() {
    int n;
    std::cin >> n;
    std::vector<int> A(n + 1);
    int positiveIndex = 0; // 记录最后一个正数的下标
    for (int i = 1; i <= n; i++) {
        std::cin >> A[i];
        if (A[i] > 0) {
            positiveIndex = i;
        }
    }

    std::vector<std::pair<int, int>> res;
    // 把操作 a := a + b 连续加入 t 次
    auto add = [&](int a, int b, int t) {
        while (t--) {
            res.push_back({a, b});
        }
    };
    if (positiveIndex && n >= 2) {
        // 情况一：存在正数
        add(positiveIndex, positiveIndex, 5); // a_p *= 2^5 = 32，保证 >= 32
        add(2, positiveIndex, 2);             // a_2 = a_2 + 2*a_p >= 44 > 20 >= a_1
        for (int i = 3; i <= n; i++) {
            add(i, i - 1, 2); // a_i = a_i + 2*a_{i-1} > a_{i-1}，严格递增
        }
    }
    if (!positiveIndex) {
        // 情况二：全部非正，从右往左让 a_i += a_{i+1}，因元素 <= 0 故处理后仍非降
        for (int i = n - 1; i >= 1; i--) {
            add(i, i + 1, 1);
        }
    }
    std::cout << res.size() << '\n';
    for (auto [a, b] : res) {
        std::cout << a << ' ' << b << '\n';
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
