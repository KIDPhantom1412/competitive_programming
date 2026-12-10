#include <iostream>
#include <vector>

void solve() {
    int n;
    std::cin >> n;
    std::vector<std::vector<int>> board(n + 1, std::vector<int>(n + 1));
    for (int i = 1; i <= n; i++) {
        std::cin >> board[i][i];
    }
    for (int i = 1; i <= n; i++) {
        // 区域 i 从对角线 (i,i) 出发，还需要再填 board[i][i] - 1 个格子
        int x = i, y = i;
        for (int j = 0; j < board[i][i] - 1; j++) {
            // 能向左就向左（贴着已填区域），否则向下
            if (y - 1 >= 1 && board[x][y - 1] == 0) {
                y--;
                board[x][y] = board[i][i];
            } else {
                x++;
                board[x][y] = board[i][i];
            }
        }
    }
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= i; j++) {
            std::cout << board[i][j] << ' ';
        }
        std::cout << '\n';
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
