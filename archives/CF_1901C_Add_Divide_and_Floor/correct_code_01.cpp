#include <algorithm>
#include <iostream>
#include <limits>
#include <vector>

void solve() {
    int n;
    std::cin >> n;
    int mn = std::numeric_limits<int>::max();
    int mx = std::numeric_limits<int>::min();
    for (int i = 0; i < n; i++) {
        int a;
        std::cin >> a;
        mn = std::min(mn, a);
        mx = std::max(mx, a);
    }
    // 操作单调保序，只需让最小值与最大值相等，中间元素会自动被夹在两者之间
    // 每步恰把极差 d = mx - mn 变为 floor(d/2)，故操作次数 = d 的二进制位数
    std::vector<int> xs;
    while (mx != mn) {
        if (mx % 2) {
            // mx 为奇数时取 x = 0，配合 mn 的奇偶性使极差向下取整折半
            xs.push_back(0);
            mx /= 2;
            mn /= 2;
        } else {
            // mx 为偶数时取 x = 1，配合 mn 的奇偶性使极差向下取整折半
            xs.push_back(1);
            mx = (mx + 1) / 2;
            mn = (mn + 1) / 2;
        }
    }
    std::cout << xs.size() << '\n';
    // 操作次数不超过 n 时才需要输出具体的 x 方案
    if (!xs.empty() && int(xs.size()) <= n) {
        for (int x : xs) {
            std::cout << x << ' ';
        }
        std::cout << '\n';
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
