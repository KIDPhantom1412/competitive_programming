#include <algorithm>
#include <iostream>
#include <string>

void solve() {
    int n;
    std::cin >> n;
    std::string res;
    // 找到最小的不能整除 n 的正整数 k，它等于最少需要的字符种类数
    int cnt = 1;
    while (n % cnt == 0) {
        cnt++;
    }
    // 周期为 k 的串：第 i 位放 'a' + i % k
    for (int i = 0; i < n; i++) {
        char c = 'a' + (i % cnt);
        res += c;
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
