// M1937 Four-Factor Product
// tau(x) = 4 iff x = p^3 or x = p * q with p, q distinct
// primes. For a product a_i * a_j (both >= 2) this leaves only
// two patterns: two distinct primes, or a prime p together
// with p^2. (Any a with Omega(a) >= 3, or of the form p^2 * q
// or p^3, can never be part of such a pair.) So sieve the
// smallest prime factor up to 1e7, classify each a_i as prime
// p, prime square p^2, or other, and combine the counts:
// C(#primes, 2) - sum_p C(cntP[p], 2) + sum_p cntP[p]*cntSq[p].
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> a(N);
    int mx = 0;
    for (int i = 0; i < N; i++) {
        cin >> a[i];
        mx = max(mx, a[i]);
    }
    vector<int> spf(mx + 1, 0);
    for (int i = 2; i <= mx; i++) {
        if (spf[i] == 0) {
            spf[i] = i;
            if ((long long)i * i <= mx)
                for (long long j = 1LL * i * i; j <= mx; j += i)
                    if (spf[(int)j] == 0) spf[(int)j] = i;
        }
    }
    spf[1] = 1;
    unordered_map<int, long long> cntP, cntSq;
    long long primes = 0;
    for (int x : a) {
        int p = spf[x];
        if (p == x) {
            cntP[x]++;
            primes++;
        } else if (x / p == p) {
            cntSq[p]++;
        }
    }
    long long ans = primes * (primes - 1) / 2;
    for (auto& kv : cntP) ans -= kv.second * (kv.second - 1) / 2;
    for (auto& kv : cntSq) {
        auto it = cntP.find(kv.first);
        if (it != cntP.end()) ans += it->second * kv.second;
    }
    cout << ans << "\n";
    return 0;
}
