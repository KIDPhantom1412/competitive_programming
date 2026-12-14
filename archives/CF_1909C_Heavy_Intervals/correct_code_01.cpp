#include <algorithm>
#include <cstdint>
#include <functional>
#include <iostream>
#include <stack>
#include <utility>
#include <vector>

void solve() {
    int n;
    std::cin >> n;
    std::vector<std::pair<int, bool>> bracket;
    for (int i = 0; i < n; i++) {
        int idx;
        std::cin >> idx;
        bracket.push_back({idx, false});
    }
    for (int i = 0; i < n; i++) {
        int idx;
        std::cin >> idx;
        bracket.push_back({idx, true});
    }
    std::vector<int> cost(n);
    for (int& c : cost) {
        std::cin >> c;
    }

    std::sort(bracket.begin(), bracket.end());
    std::vector<int> interval;
    std::stack<int> stk;
    for (auto [idx, isRight] : bracket) {
        if (!isRight) {
            stk.push(idx);
        } else {
            // 当前右端点匹配最近的未使用左端点。
            interval.push_back(idx - stk.top());
            stk.pop();
        }
    }

    // 短区间分配大权值。
    std::sort(interval.begin(), interval.end());
    std::sort(cost.begin(), cost.end(), std::greater<int>());
    int64_t res = 0;
    for (int i = 0; i < n; i++) {
        res += int64_t(cost[i]) * interval[i];
    }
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
