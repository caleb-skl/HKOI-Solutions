#include <bits/stdc++.h>
using namespace std;

// NP1503: a triple (x, y, z) is determined by its endpoints:
// y must be the midpoint of x and z, and nothing else about
// y is constrained. So the triples are in bijection with
// pairs (x, z), x < z, of the same colour and the same
// parity (so the midpoint is an integer), and the score sum
// factorises per (colour, parity) class. With cnt = class
// size, Si = sum of positions, Sv = sum of numbers and
// Siv = sum of position*number over the class, the pairs
// contribute (cnt - 2) * Siv + Si * Sv: each element's
// i*v term appears in cnt - 1 pairs, and the cross terms
// x*v_z + z*v_x sum to Si*Sv - Siv. Everything is computed
// modulo 10007, in O(n log n).

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("sum.in", "r", stdin)) return 0;
    if (!freopen("sum.out", "w", stdout)) return 0;
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<long long> num(n + 1), col(n + 1);
    for (int i = 1; i <= n; i++) cin >> num[i];
    for (int i = 1; i <= n; i++) cin >> col[i];
    struct Item { long long col; int par; long long idx, val; };
    vector<Item> items;
    items.reserve(n);
    for (int i = 1; i <= n; i++) items.push_back({col[i], i & 1, i, num[i]});
    sort(items.begin(), items.end(), [](const Item &a, const Item &b) {
        if (a.col != b.col) return a.col < b.col;
        return a.par < b.par;
    });
    const long long MOD = 10007;
    long long ans = 0;
    for (size_t s = 0; s < items.size(); ) {
        size_t e = s;
        long long cnt = 0, Si = 0, Sv = 0, Siv = 0;
        while (e < items.size() && items[e].col == items[s].col && items[e].par == items[s].par) {
            cnt++;
            Si = (Si + items[e].idx) % MOD;
            Sv = (Sv + items[e].val) % MOD;
            Siv = (Siv + (items[e].idx % MOD) * (items[e].val % MOD)) % MOD;
            e++;
        }
        long long term = ((cnt - 2) % MOD + MOD) % MOD * Siv % MOD;
        term = (term + Si * Sv) % MOD;
        ans = (ans + term) % MOD;
        s = e;
    }
    cout << ans % MOD << "\n";
    return 0;
}
