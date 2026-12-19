#include <algorithm>
#include <iostream>
#include <vector>

void solve() {
    int n, m;
    std::cin >> n >> m;
    std::vector<int> A(m);
    for (int& a : A) {
        std::cin >> a;
    }
    // 教室编号升序也保证楼层非降。
    std::sort(A.begin(), A.end());
    int i = 0, j = A.size() - 1;
    for (int k = 1; k <= n; k++) {
        // 相邻两组共用一对教室，起点相反，每节课恰好错开。
        if (k % 2) {
            for (int s = 0; s < 3; s++) {
                std::cout << A[i] << ' ' << A[j] << ' ';
            }
        } else {
            for (int s = 0; s < 3; s++) {
                std::cout << A[j] << ' ' << A[i] << ' ';
            }
            // 两组都安排完后，再取下一对。
            i++, j--;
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
