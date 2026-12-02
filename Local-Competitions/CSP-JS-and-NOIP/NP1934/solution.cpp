#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007LL;

static long long modpow(long long a, long long e) {
    long long r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("string.in", "r", stdin)) return 0;
    if (!freopen("string.out", "w", stdout)) return 0;
    int n;
    if (!(cin >> n)) return 0;
    long long cnt[26] = {0};
    int got = 0;
    char ch;
    while (got < n && cin >> ch) {
        if (ch >= 'a' && ch <= 'z') {
            cnt[ch - 'a']++;
            got++;
        }
    }
    vector<long long> fact(n + 1), invFact(n + 1);
    fact[0] = 1;
    for (int i = 1; i <= n; i++) fact[i] = fact[i - 1] * i % MOD;
    invFact[n] = modpow(fact[n], MOD - 2);
    for (int i = n; i > 0; i--) invFact[i - 1] = invFact[i] * i % MOD;
    long long odd = 0;
    for (int c = 0; c < 26; c++) if (cnt[c] % 2 == 1) odd++;
    long long pal = 0;
    if (odd <= 1) {
        pal = fact[n / 2];
        for (int c = 0; c < 26; c++) {
            pal = pal * invFact[cnt[c] / 2] % MOD;
            pal = pal * fact[cnt[c]] % MOD;
        }
    }
    long long ans = (fact[n] - pal + MOD) % MOD;
    cout << ans << "\n";
    return 0;
}
