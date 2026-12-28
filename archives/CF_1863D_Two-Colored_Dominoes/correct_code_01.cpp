#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

void solve() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::string> board(n);
    for (int i = 0; i < n; i++) {
        std::cin >> board[i];
    }

    // 行约束只由竖骨牌决定：从上到下逐行把本行未染色的 U 格对半分染
    for (int i = 0; i < n; i++) {
        // 上一行处理时已把其 U 格下方的 D 格改成 B/W，这里统计到的只有本行新开始的 U 格
        int cnt = 0;
        for (int j = 0; j < m; j++) {
            char c = board[i][j];
            cnt += c == 'U' || c == 'D';
        }
        if (cnt % 2) {
            std::cout << -1 << '\n';
            return;
        }
        cnt /= 2;
        for (int j = 0; j < m; j++) {
            char& c = board[i][j];
            cnt -= c == 'U' || c == 'D';
            if (c == 'U') {
                // cnt >= 0 的格子属于前一半，染 W；其余属于后一半，染 B
                c = cnt >= 0 ? 'W' : 'B';
                // 同一块骨牌的下半格与上半格异色
                board[i + 1][j] = cnt >= 0 ? 'B' : 'W';
            } else if (c == 'D') {
                c = cnt >= 0 ? 'W' : 'B';
            }
        }
    }

    // 列约束只由横骨牌决定：从左到右逐列把本列未染色的 L 格对半分染
    for (int j = 0; j < m; j++) {
        int cnt = 0;
        for (int i = 0; i < n; i++) {
            char c = board[i][j];
            cnt += c == 'L' || c == 'R';
        }
        if (cnt % 2) {
            std::cout << -1 << '\n';
            return;
        }
        cnt /= 2;
        for (int i = 0; i < n; i++) {
            char& c = board[i][j];
            cnt -= c == 'L' || c == 'R';
            if (c == 'L') {
                c = cnt >= 0 ? 'W' : 'B';
                // 同一块骨牌的右半格与左半格异色
                board[i][j + 1] = cnt >= 0 ? 'B' : 'W';
            } else if (c == 'R') {
                c = cnt >= 0 ? 'W' : 'B';
            }
        }
    }

    for (const auto& row : board) {
        std::cout << row << '\n';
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
