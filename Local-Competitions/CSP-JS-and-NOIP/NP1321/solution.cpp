#include <bits/stdc++.h>
using namespace std;

// NP1321: building heights with interval increments, the
// minimum number of operations is h_1 + sum of positive
// rises: scan left to right, and whenever the height rises
// by d the extra d must be started by operations beginning
// at or before this pile, while drops cost nothing (open
// intervals simply end).

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("block.in", "r", stdin)) return 0;
    if (!freopen("block.out", "w", stdout)) return 0;
    int n;
    if (!(cin >> n)) return 0;
    long long ans = 0;
    long long prev = 0;
    for (int i = 0; i < n; i++) {
        long long h;
        cin >> h;
        if (h > prev) ans += h - prev;
        prev = h;
    }
    cout << ans << "\n";
    return 0;
}
