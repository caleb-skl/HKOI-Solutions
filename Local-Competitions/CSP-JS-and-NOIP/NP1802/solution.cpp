#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("fight.in", "r", stdin)) return 0;
    if (!freopen("fight.out", "w", stdout)) return 0;
    int n;
    if (!(cin >> n)) return 0;
    vector<long long> c(n + 1);
    for (int i = 1; i <= n; i++) cin >> c[i];
    long long m, p1, s1, s2;
    cin >> m >> p1 >> s1 >> s2;
    c[p1] += s1;
    __int128 dragon = 0, tiger = 0;
    for (int i = 1; i < m; i++) dragon += (__int128)c[i] * (m - i);
    for (int i = m + 1; i <= n; i++) tiger += (__int128)c[i] * (i - m);
    int bestP = 1;
    __int128 bestDiff = -1;
    for (int p = 1; p <= n; p++) {
        __int128 d = dragon, t = tiger;
        if (p < m) d += (__int128)s2 * (m - p);
        else if (p > m) t += (__int128)s2 * (p - m);
        __int128 diff = d >= t ? d - t : t - d;
        if (bestDiff < 0 || diff < bestDiff) {
            bestDiff = diff;
            bestP = p;
        }
    }
    cout << bestP << "\n";
    return 0;
}
