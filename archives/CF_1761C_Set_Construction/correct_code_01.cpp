#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

void solve() {
    int n;
    std::cin >> n;
    std::vector<std::vector<int>> A(n + 1);
    for (int i = 1; i <= n; i++) {
        A[i].push_back(i); // 自己的编号保证集合非空，也能排除多余的包含关系。
    }
    for (int i = 1; i <= n; i++) {
        int j = 1;
        std::string b;
        std::cin >> b;
        for (char c : b) {
            if (c == '1') {
                A[j].push_back(i); // 第 i 行第 j 列为 1，将编号 i 放入集合 j。
            }
            j++;
        }
    }

    for (int i = 1; i <= n; i++) {
        std::cout << A[i].size() << ' ';
        for (int a : A[i]) {
            std::cout << a << ' ';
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
