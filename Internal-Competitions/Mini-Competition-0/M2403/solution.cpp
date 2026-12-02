// M2403 Love Potion
// Fix the target time unit tau = 0.  Perfume i applied at
// integer time s covers tau iff s in [-T_i + 1, 0]; with
// u = -s in [0, T_i - 1] all application times must be
// distinct, so we choose distinct slots u, perfume i may
// use any slot u <= T_i - 1, maximising total power.  Only
// slots 0..N-1 can matter (compress any feasible assignment
// down by rank).  This is the classic weighted unit-job
// scheduling with deadlines: process perfumes by decreasing
// A and give each the largest free slot <= min(T_i, N) - 1,
// using a DSU "largest free slot" structure.
#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> p;
    DSU(int n = 0) { init(n); }
    void init(int n) { p.resize(n + 1); iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    void take(int x) { p[x] = find(x - 1); } // x >= 1, slot x-1 (0-based slot+1 encoding)
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<pair<long long, long long>> v(N); // (A, T)
    for (int i = 0; i < N; i++) cin >> v[i].second >> v[i].first;
    sort(v.begin(), v.end(), greater<>()); // by A desc
    DSU dsu(N); // slots encoded 1..N for u = 0..N-1; find(k) = largest free slot <= k (encoded), 0 = none
    long long ans = 0;
    for (auto& [A, T] : v) {
        long long cap = min<long long>(T, N); // slots u in [0, cap-1], encoded 1..cap
        int s = dsu.find((int)cap);
        if (s > 0) {
            ans += A;
            dsu.take(s);
        }
    }
    cout << ans << "\n";
    return 0;
}
