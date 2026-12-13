#include <algorithm>
#include <iostream>
#include <print>
#include <string>

void solve() {
    std::string s;
    std::cin >> s;
    int n = s.size();
    std::cout << 3 << '\n';
    std::println("R {}", n - 1); // 复制原串倒数第二个字符，使 L n 合法
    std::println("L {}", n);     // 以原串首字符为中心，除末字符外均已对称
    std::println("L 2");         // 当前第二个字符恰好等于末字符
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
