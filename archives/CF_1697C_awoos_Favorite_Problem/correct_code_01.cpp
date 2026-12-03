#include <iostream>
#include <string>
#include <vector>

void solve() {
    int n;
    std::cin >> n;
    std::string s, t;
    std::cin >> s >> t;
    std::vector<int> idxS, idxT;
    // 只保留非 'b' 字符的位置：'b' 可自由穿行，不影响 a/c 的相对顺序
    for (int i = 0; i < n; i++) {
        if (s[i] != 'b') {
            idxS.push_back(i);
        }
        if (t[i] != 'b') {
            idxT.push_back(i);
        }
    }
    if (idxS.size() != idxT.size()) {
        std::cout << "NO" << '\n';
        return;
    }

    for (int i = 0; i < int(idxS.size()); i++) {
        // 删 'b' 后的序列必须完全相同：既有字符种类/个数，也有 a 与 c 的先后顺序
        if (s[idxS[i]] != t[idxT[i]]) {
            std::cout << "NO" << '\n';
            return;
        }
        // 'a' 只能右移（跨过 'b'），'c' 只能左移（跨过 'b'）
        if ((s[idxS[i]] == 'a' && idxS[i] > idxT[i]) || (s[idxS[i]] == 'c' && idxS[i] < idxT[i])) {
            std::cout << "NO" << '\n';
            return;
        }
    }
    std::cout << "YES" << '\n';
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
