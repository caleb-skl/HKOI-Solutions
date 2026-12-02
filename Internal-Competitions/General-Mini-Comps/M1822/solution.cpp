// M1822 Power Tower
// a_1^(a_2^(...^a_n)) mod m.  Euler totient chain from m (at most ~31
// steps for m <= 1e9).  cap[i] is the tower from i capped at 1e18; the
// recursion uses the exact exponent when it is < 30, otherwise the
// exponent modulo phi with a +phi correction for non-coprime bases
// (valid once the true exponent is >= 30 >= any prime exponent in m).
#include <bits/stdc++.h>
using namespace std;
using int64 = long long;
const int64 INF = (int64)4e18;

int64 mulCap(int64 a, int64 b, int64 cap) {
    __int128 r = (__int128)a * b;
    return r > cap ? cap : (int64)r;
}
int64 powCap(int64 base, int64 exp, int64 cap) {
    int64 r = 1;
    while (exp) {
        if (exp & 1) r = mulCap(r, base, cap);
        exp >>= 1;
        if (exp) base = mulCap(base, base, cap);
    }
    return r;
}
int64 powMod(int64 base, int64 exp, int64 mod) {
    if (mod == 1) return 0;
    int64 r = 1 % mod;
    base %= mod;
    while (exp) {
        if (exp & 1) r = (int64)((__int128)r * base % mod);
        base = (int64)((__int128)base * base % mod);
        exp >>= 1;
    }
    return r;
}
int64 eulerPhi(int64 x) {
    int64 r = x;
    for (int64 p = 2; p * p <= x; p += (p == 2 ? 1 : 2)) {
        if (x % p == 0) {
            while (x % p == 0) x /= p;
            r = r / p * (p - 1);
        }
    }
    if (x > 1) r = r / x * (x - 1);
    return r;
}

int n;
vector<int64> a;
vector<int64> capv;      // capv[i] = min(tower from i, INF), 1-indexed
vector<int64> chain;     // chain[0] = m, chain[d+1] = phi(chain[d]), ends with 1

int64 towerMod(int i, size_t d) {
    int64 mod = chain[d];
    if (mod == 1) return 0;
    if (i == n) return a[i] % mod;
    if (capv[i + 1] < 30) {
        return powMod(a[i], capv[i + 1], mod);
    }
    int64 e = towerMod(i + 1, d + 1);
    if (std::gcd(a[i], mod) != 1) e += chain[d + 1]; // +phi(mod)
    return powMod(a[i], e, mod);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int64 m;
    if (!(cin >> n >> m)) return 0;
    a.assign(n + 2, 0);
    for (int i = 1; i <= n; i++) cin >> a[i];
    capv.assign(n + 3, 0);
    capv[n] = a[n];
    for (int i = n - 1; i >= 1; i--) capv[i] = powCap(a[i], capv[i + 1], INF);
    chain.push_back(m);
    while (chain.back() != 1) chain.push_back(eulerPhi(chain.back()));
    cout << towerMod(1, 0) << "\n";
    return 0;
}
