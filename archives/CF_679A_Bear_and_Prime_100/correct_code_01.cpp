#include <iostream>
#include <string>
#include <vector>

void solve() {
    int n = 100;
    std::vector<int> prime;
    std::vector<bool> isComposite(n + 1);
    for (int i = 2; i <= n; i++) {
        if (!isComposite[i]) {
            prime.push_back(i);
        }
        for (int p : prime) {
            if (p * i > n) {
                break;
            }
            isComposite[p * i] = true;
            if (i % p == 0) {
                break;
            }
        }
    }

    // 100 以内的合数必有质因子 2、3、5、7（11^2 = 121 > 100）
    for (int i = 0; prime[i] <= 7; i++) {
        std::cout << prime[i] << std::endl;
        std::string verdict;
        std::cin >> verdict;
        if (verdict == "yes") {
            // 问 p*q 而不是 q。j 从 i 开始，从而包含 p^2，用来识别素数幂
            for (int j = i; prime[j] * prime[i] <= n; j++) {
                std::cout << prime[i] * prime[j] << std::endl;
                std::cin >> verdict;
                if (verdict == "yes") {
                    std::cout << "composite" << std::endl;
                    return;
                }
            }
            // 没有任何 p*q 整除 x，说明 x 就是质数 p
            break;
        }
    }

    std::cout << "prime" << std::endl;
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
