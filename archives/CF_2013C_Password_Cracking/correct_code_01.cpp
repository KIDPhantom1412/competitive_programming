#include <algorithm>
#include <iostream>
#include <ostream>
#include <string>

void solve() {
    int n;
    std::cin >> n;

    // 先探测字符 '0' 是否存在
    std::string s = "0";
    std::cout << "? " + s << std::endl;
    int verdict;
    std::cin >> verdict;
    if (verdict == 0) {
        // 密码中没有 0，只能是全 1
        std::cout << "! " + std::string(n, '1') << std::endl;
        return;
    }

    bool backward = false; // false：向右接；true：向左接
    auto append = [&](int d) -> std::string {
        char c = '0' + d;
        return backward ? c + s : s + c;
    };

    for (int i = 2; i <= n; i++) {
        // 先尝试接 '0'
        std::cout << "? " + append(0) << std::endl;
        std::cin >> verdict;
        if (verdict == 1) {
            s = append(0);
        } else {
            if (!backward) {
                // 再尝试接 '1'，两种都接不上说明 s 已经是密码的后缀
                std::cout << "? " + append(1) << std::endl;
                std::cin >> verdict;
                if (verdict) {
                    s = append(1);
                } else {
                    backward = true;
                }
            }
            if (backward) {
                // 改为向左接：'0' 不行就只能是 '1'
                std::cout << "? " + append(0) << std::endl;
                std::cin >> verdict;
                s = verdict ? append(0) : append(1);
            }
        }
    }
    std::cout << "! " + s << std::endl;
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
