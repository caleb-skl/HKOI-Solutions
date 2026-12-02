#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("area.in", "r", stdin)) return 0;
    if (!freopen("area.out", "w", stdout)) return 0;
    long long a, b, c;
    if (!(cin >> a >> b >> c)) return 0;
    __int128 sq = (__int128)a * a;
    __int128 rect = (__int128)b * c;
    cout << (sq > rect ? "Alice" : "Bob") << "\n";
    return 0;
}
