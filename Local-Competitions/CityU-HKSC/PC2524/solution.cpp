#include <bits/stdc++.h>
using namespace std;

// PC2524: with P_m(i) = number of occurrences of value m in
// A[1..i], a subarray [l..r] is perfect iff P_m(l-1) and
// P_m(r) agree modulo m for EVERY m. Hash the whole residue
// vector: H(p) = sum over m of R(m, P_m(p) mod m), where
// R(m, s) is a splitmix64 hash of the pair (m, s) — two
// independent seeds give a 128-bit fingerprint. Stepping p
// forward by one changes only the coordinate of A[p], so H
// updates in O(1); the answer is the number of pairs
// p < r with equal fingerprints, counted with a hash map.

static inline unsigned long long splitmix64(unsigned long long x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<int> A(N + 1);
    for (int i = 1; i <= N; i++) cin >> A[i];
    vector<int> cnt(M + 2, 0);
    unsigned long long h1 = 0, h2 = 0;
    unordered_map<unsigned long long, unordered_map<unsigned long long, long long>> seen;
    seen.reserve(N * 2);
    seen[h1][h2] = 1;  // p = 0
    long long ans = 0;
    for (int i = 1; i <= N; i++) {
        int m = A[i];
        int t = ++cnt[m];              // P_m(i) = t
        int newRes = t % m;
        int oldRes = (t - 1) % m;
        if (newRes != oldRes) {
            unsigned long long keyBase = (unsigned long long)(unsigned int)m * 1000000007ULL;
            h1 += splitmix64(keyBase ^ (unsigned long long)newRes) - splitmix64(keyBase ^ (unsigned long long)oldRes);
            h2 += splitmix64(keyBase ^ (unsigned long long)newRes ^ 0xA0761D6478BD642FULL)
                - splitmix64(keyBase ^ (unsigned long long)oldRes ^ 0xA0761D6478BD642FULL);
        }
        auto& inner = seen[h1];
        auto it = inner.find(h2);
        if (it != inner.end()) ans += it->second;
        inner[h2]++;
    }
    cout << ans << "\n";
    return 0;
}
