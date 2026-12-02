// M0622 Tribes
// Resident i states "resident X_i is in tribe Z_i" (1 = Truth,
// 0 = Falsity).  With t_v = 1 for Truth, the statement is true
// iff t_{X_i} == Z_i, and consistency demands t_i equals that
// truth value: t_i XOR t_{X_i} = 1 XOR Z_i.  A disjoint-set
// union with parity tracks these constraints; a contradiction
// means no assignment exists (-1).  Each component then has
// exactly two assignments (flip or not), and the answer adds
// the larger Truth count of the two, component by component.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> parent(N + 1), pw(N + 1, 0), sz(N + 1, 1);
    iota(parent.begin(), parent.end(), 0);
    function<pair<int, int>(int)> find = [&](int x) -> pair<int, int> {
        if (parent[x] == x) return {x, 0};
        auto r = find(parent[x]);
        parent[x] = r.first;
        pw[x] ^= r.second;
        return {parent[x], pw[x]};
    };
    bool ok = true;
    for (int i = 1; i <= N; i++) {
        int X, Z;
        cin >> X >> Z;
        int w = 1 ^ Z; // require t_i XOR t_X = w
        auto a = find(i), b = find(X);
        if (a.first == b.first) {
            if ( (a.second ^ b.second) != w) ok = false;
        } else {
            int ra = a.first, rb = b.first;
            // attach ra under rb; need pw[ra] s.t. t_i ^ t_X = w
            // t_i = pa ^ t_ra, t_X = pb ^ t_rb, t_ra = pw[ra] ^ t_rb
            // => pa ^ pw[ra] ^ pb = w => pw[ra] = pa ^ pb ^ w
            if (sz[ra] > sz[rb]) {
                // attach rb under ra instead: symmetric, recompute
                // t_rb = pw[rb] ^ t_ra with pa ^ pb ^ pw[rb] = w
                parent[rb] = ra;
                pw[rb] = a.second ^ b.second ^ w;
                sz[ra] += sz[rb];
            } else {
                parent[ra] = rb;
                pw[ra] = a.second ^ b.second ^ w;
                sz[rb] += sz[ra];
            }
        }
    }
    if (!ok) {
        cout << -1 << "\n";
        return 0;
    }
    vector<array<int, 2>> cnt(N + 1);
    for (int i = 1; i <= N; i++) {
        auto r = find(i);
        cnt[r.first][r.second]++; // members whose t = root-value XOR parity: parity p means t_i = t_root ^ p; count by p
    }
    long long ans = 0;
    vector<char> seen(N + 1, 0);
    for (int i = 1; i <= N; i++) {
        auto r = find(i);
        if (seen[r.first]) continue;
        seen[r.first] = 1;
        // root value 0: truth count = members with parity 1
        // root value 1: truth count = members with parity 0
        ans += max(cnt[r.first][0], cnt[r.first][1]);
    }
    cout << ans << "\n";
    return 0;
}
