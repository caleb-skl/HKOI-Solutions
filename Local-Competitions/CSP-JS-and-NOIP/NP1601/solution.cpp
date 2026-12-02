#include <bits/stdc++.h>
using namespace std;

// NP1601: for each of the three pack types, buy ceil(n / size)
// packs; take the cheapest total.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("pencil.in", "r", stdin)) return 0;
    if (!freopen("pencil.out", "w", stdout)) return 0;
    long long n;
    if (!(cin >> n)) return 0;
    long long ans = LLONG_MAX;
    for (int i = 0; i < 3; i++) {
        long long size, price;
        cin >> size >> price;
        long long packs = (n + size - 1) / size;
        ans = min(ans, packs * price);
    }
    cout << ans << "\n";
    return 0;
}
