#include <bits/stdc++.h>
using namespace std;

// NP1311: after 10^k rounds the child has moved m * 10^k
// places, so the answer is (x + m * (10^k mod n)) mod n,
// with fast modular exponentiation (k up to 1e9).

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("circle.in", "r", stdin)) return 0;
    if (!freopen("circle.out", "w", stdout)) return 0;
    long long n, m, k, x;
    if (!(cin >> n >> m >> k >> x)) return 0;
    long long base = 10 % n;
    long long res = 1 % n;
    long long e = k;
    while (e > 0) {
        if (e & 1) res = res * base % n;
        base = base * base % n;
        e >>= 1;
    }
    long long ans = (x + (m % n) * res) % n;
    cout << ans << "\n";
    return 0;
}
