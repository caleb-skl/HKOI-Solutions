#include <bits/stdc++.h>
using namespace std;

// NP1502: replace every '?' by the number of mines among
// its (up to) eight neighbouring cells; '*' stays '*'.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("mine.in", "r", stdin)) return 0;
    if (!freopen("mine.out", "w", stdout)) return 0;
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<string> g(n);
    for (int i = 0; i < n; i++) cin >> g[i];
    string out;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (g[i][j] == '*') {
                out.push_back('*');
            } else {
                int cnt = 0;
                for (int di = -1; di <= 1; di++) {
                    for (int dj = -1; dj <= 1; dj++) {
                        if (di == 0 && dj == 0) continue;
                        int ni = i + di, nj = j + dj;
                        if (ni >= 0 && ni < n && nj >= 0 && nj < m && g[ni][nj] == '*') cnt++;
                    }
                }
                out.push_back(char('0' + cnt));
            }
        }
        out.push_back('\n');
    }
    cout << out;
    return 0;
}
