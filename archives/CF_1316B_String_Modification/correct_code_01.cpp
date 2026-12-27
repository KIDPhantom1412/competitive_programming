#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

std::string modify(const std::string& s, int k) {
    int n = s.size();
    std::string a = s.substr(0, k - 1);
    std::string b = s.substr(k - 1);
    // 每次翻转都把后缀的下一个字符送到前面，同时翻转一次前缀 a。
    if ((n - k + 1) % 2) {
        std::reverse(a.begin(), a.end());
    }
    return b + a;
}

void solve() {
    int n;
    std::cin >> n;
    std::string s;
    std::cin >> s;
    // 结果首字符是 s[k - 1]，只需记录最小字符的所有下标。
    char smallestChar = 'z' + 1;
    std::vector<int> smallestIdx;
    for (int i = 0; i < n; i++) {
        if (s[i] < smallestChar) {
            smallestChar = s[i];
            smallestIdx = {i};
        } else if (s[i] == smallestChar) {
            smallestIdx.push_back(i);
        }
    }

    std::string res1 = s;
    int res2 = 1;
    for (int idx : smallestIdx) {
        std::string t = modify(s, idx + 1);
        // 候选 k 递增，只有严格变优时才更新，平局保留更小的 k。
        if (t < res1) {
            res1 = t;
            res2 = idx + 1;
        }
    }

    std::cout << res1 << '\n';
    std::cout << res2 << '\n';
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
