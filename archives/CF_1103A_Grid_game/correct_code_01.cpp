#include <algorithm>
#include <iostream>
#include <string>

void solve() {
    std::string tiles;
    std::cin >> tiles;
    // a：下一块竖骨牌是否放在下半列；b：下一块横骨牌是否放在左半行。
    bool a = false, b = false;
    for (char tile : tiles) {
        if (tile == '0') {
            if (!a) {
                std::cout << "1 1" << '\n';
            } else {
                std::cout << "3 1" << '\n';
            }
            a = !a; // 两块竖骨牌填满并清空第 1 列。
        } else {
            if (!b) {
                std::cout << "4 3" << '\n';
            } else {
                std::cout << "4 1" << '\n';
            }
            b = !b; // 两块横骨牌填满并清空第 4 行。
        }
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
