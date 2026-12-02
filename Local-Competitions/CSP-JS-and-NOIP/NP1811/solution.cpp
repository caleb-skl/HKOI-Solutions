#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("road.in", "r", stdin)) return 0;
    if (!freopen("road.ans", "w", stdout)) return 0;
    int n;
    if (!(cin >> n)) return 0;
    long long ans = 0, prev = 0;
    for (int i = 0; i < n; i++) {
        long long d;
        cin >> d;
        if (d > prev) ans += d - prev;
        prev = d;
    }
    cout << ans << "\n";
    return 0;
}
