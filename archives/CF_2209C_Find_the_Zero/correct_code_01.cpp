#include <iostream>

void solve() {
    int n;
    int verdict;
    std::cin >> n;
    // 留出位置 1、2，其余每对一旦相等就找到了两个零。
    for (int i = 2; i <= n; i++) {
        std::cout << "? " << i * 2 - 1 << ' ' << i * 2 << std::endl;
        std::cin >> verdict;
        if (verdict) {
            std::cout << "! " << i * 2 << std::endl;
            return;
        }
    }

    // 若位置 1 为零，则位置 3、4 中必有一个零。
    std::cout << "? 1 3" << std::endl;
    std::cin >> verdict;
    if (verdict) {
        std::cout << "! 1" << std::endl;
        return;
    }
    std::cout << "? 1 4" << std::endl;
    std::cin >> verdict;
    if (verdict) {
        std::cout << "! 1" << std::endl;
        return;
    }
    // 两次都不等，位置 1 非零，剩下的零只能在位置 2。
    std::cout << "! 2" << std::endl;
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
