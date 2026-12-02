#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007LL;

long long modpow(long long a, long long e) {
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
    if (!freopen("heap.in", "r", stdin)) return 0;
    if (!freopen("heap.out", "w", stdout)) return 0;
    int n, q;
    if (!(cin >> n >> q)) return 0;
    vector<long long> fact(n + 1), invInt(n + 2);
    fact[0] = 1;
    for (int i = 1; i <= n; i++) fact[i] = fact[i - 1] * i % MOD;
    invInt[1] = 1;
    for (int i = 2; i <= n + 1; i++)
        invInt[i] = MOD - MOD / i * invInt[MOD % i] % MOD;
    vector<int> parent(n);
    vector<int> sz(n, 1);
    vector<long long> prod(n, 1);
    iota(parent.begin(), parent.end(), 0);
    function<int(int)> find = [&](int x) {
        int r = x;
        while (parent[r] != r) r = parent[r];
        while (parent[x] != x) {
            int nxt = parent[x];
            parent[x] = r;
            x = nxt;
        }
        return r;
    };
    long long ans = 0;
    for (int i = 0; i < q; i++) {
        int type;
        cin >> type;
        if (type == 1) {
            long long xp, yp;
            cin >> xp >> yp;
            int x = (int)((xp + ans) % n);
            int y = (int)((yp + ans) % n);
            int rx = find(x), ry = find(y);
            // attach root of x's tree under root of y's tree:
            // only y-root's subtree size changes: sz[ry] -> sz[rx] + sz[ry]
            long long newProd = prod[rx] * prod[ry] % MOD;
            newProd = newProd * invInt[sz[ry]] % MOD;
            newProd = newProd * (sz[rx] + sz[ry]) % MOD;
            parent[rx] = ry;
            sz[ry] = sz[rx] + sz[ry];
            prod[ry] = newProd;
        } else {
            long long xp;
            cin >> xp;
            int x = (int)((xp + ans) % n);
            int r = find(x);
            ans = fact[sz[r]] * modpow(prod[r], MOD - 2) % MOD;
            cout << ans << "\n";
        }
    }
    return 0;
}
