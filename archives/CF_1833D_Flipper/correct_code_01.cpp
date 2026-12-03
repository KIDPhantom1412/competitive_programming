#include <algorithm>
#include <iostream>
#include <vector>

void solve() {
    int n;
    std::cin >> n;
    std::vector<int> A(n);
    for (int& a : A) {
        std::cin >> a;
    }

    // 让结果首元素尽量大：首元素只能是 suffix 的首个元素，或 r = n-1 时的 A[n-1]。
    // 若 n 不在首位，首元素最大为 n；若 n 在首位，则 n 无法作首元素，最大为 n-1。
    int target = (A[0] == n ? n - 1 : n);
    int pos = 0;
    for (int i = 0; i < n; i++) {
        if (A[i] == target) {
            pos = i;
        }
    }

    // r 为 suffix 起点前一位：suffix = A[r+1..n-1]。
    // target 在末尾时取 r = n-1（suffix 为空），不会比 r = n-2 差。
    int r = (pos == n - 1) ? n - 1 : pos - 1;

    std::vector<int> res(n);
    auto it = std::copy(A.begin() + r + 1, A.end(), res.begin());
    // 逆序段以 A[r] 开头，A[r] 必然被写出，之后才按与 A[0] 的大小关系贪心选择。
    *it++ = A[r];
    for (int i = r - 1; i >= 0; i--) {
        if (A[i] > A[0]) {
            *it++ = A[i];
        } else {
            copy(A.begin(), A.begin() + i + 1, it);
            break;
        }
    }

    for (int a : res) {
        std::cout << a << ' ';
    }
    std::cout << '\n';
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
