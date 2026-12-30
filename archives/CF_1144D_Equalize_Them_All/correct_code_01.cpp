#include <algorithm>
#include <iostream>
#include <unordered_map>
#include <vector>

void solve() {
    int n;
    std::cin >> n;
    std::vector<int> A(n + 1);
    std::unordered_map<int, int> cnt;
    for (int i = 1; i <= n; i++) {
        int a;
        std::cin >> a;
        A[i] = a;
        cnt[a]++;
    }

    // 取出现次数最多的值作为最终统一值
    int most = 0, time = 0;
    for (auto [a, b] : cnt) {
        if (b > time) {
            time = b;
            most = a;
        }
    }

    std::vector<std::tuple<int, int, int>> res;
    int start = 0;
    // 找到第一个 most，其左侧元素从右往左依次变成右邻（此时右邻已是 most）
    for (int i = 1; i <= n; i++) {
        if (A[i] == most) {
            start = i + 1;
            break;
        }
        // 用右邻 i+1 作为源：大于 most 用操作 2，小于 most 用操作 1
        if (A[i] > most) {
            res.push_back({2, i, i + 1});
        } else {
            res.push_back({1, i, i + 1});
        }
    }
    // 上面按从左往右收集，反转后即为从右往左的执行顺序
    std::reverse(res.begin(), res.end());
    // 右侧元素从左往右，用左邻作为源
    for (int i = start; i <= n; i++) {
        if (A[i] == most) {
            continue;
        }
        if (A[i] < most) {
            res.push_back({1, i, i - 1});
        } else {
            res.push_back({2, i, i - 1});
        }
    }
    std::cout << res.size() << '\n';
    for (auto [a, b, c] : res) {
        std::cout << a << ' ' << b << ' ' << c << '\n';
    }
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
