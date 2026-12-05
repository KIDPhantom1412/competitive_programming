#include <cstdint>
#include <iostream>
#include <vector>

void solve() {
    int n;
    std::cin >> n;
    std::vector<int> A(n);
    for (int& a : A) {
        std::cin >> a;
    }

    int64_t s = 0, x = 0;
    for (int a : A) {
        s += a;
        x ^= a;
    }

    if (x * 2 == s) {
        // 已经 good，不追加
        std::cout << 0 << "\n\n";
        return;
    }

    // s 的最高有效位
    int high = 0;
    for (int i = 0; i < 64; i++) {
        if (s >> i & 1) {
            high = i;
        }
    }

    // b1 > s 且与 s 同奇偶，保证追加后 s' 为偶数且 2x' > s'
    int64_t b1 = (1LL << (high + 1)) + (s % 2);
    s += b1;
    x ^= b1;
    // 再追加两个相同的 b2：异或不变，和增加 2 * b2
    int64_t b2 = (x * 2 - s) / 2;
    std::cout << 3 << '\n';
    std::cout << b1 << ' ' << b2 << ' ' << b2 << '\n';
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
