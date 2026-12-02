// M1864 Civilizations
// Two origins at Manhattan distance d meet after floor(d/2) years:
// their radius-t diamonds share a square iff 2t >= d and touch
// (adjacent squares) iff 2t >= d - 1.  Combination is transitive, so
// if D is the bottleneck (maximum edge) of the Manhattan MST of the
// origins, the answer is floor(D/2).  D is also the smallest
// threshold T for which the graph of pairs at distance <= T is
// connected.  With u = x + y and v = x - y, Manhattan distance
// equals the L-infinity distance max(|du|, |dv|), so connectivity
// for a given T is tested by sweeping u with a sliding window of
// points whose u differs by at most T, unioning neighbours in v
// (an ordered set); binary search then gives the smallest such T.
#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> p, r;
    DSU(int n = 0) { init(n); }
    void init(int n) { p.resize(n); r.assign(n, 0); iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (r[a] < r[b]) swap(a, b);
        p[b] = a;
        if (r[a] == r[b]) r[a]++;
        return true;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N;
    int K;
    if (!(cin >> N >> K)) return 0;
    vector<long long> U(K), V(K);
    for (int i = 0; i < K; i++) {
        long long x, y;
        cin >> x >> y;
        U[i] = x + y;
        V[i] = x - y;
    }
    if (K <= 1) {
        cout << 0 << "\n";
        return 0;
    }
    vector<int> byU(K);
    iota(byU.begin(), byU.end(), 0);
    sort(byU.begin(), byU.end(), [&](int a, int b) { return U[a] < U[b]; });

    auto connected = [&](long long T) {
        DSU dsu(K);
        int comps = K;
        set<pair<long long, int>> active; // (v, id), points with u in window
        size_t left = 0;
        for (size_t ri = 0; ri < byU.size(); ri++) {
            int p = byU[ri];
            while (U[p] - U[byU[left]] > T) {
                active.erase({V[byU[left]], byU[left]});
                left++;
            }
            auto it = active.lower_bound({V[p], -INT_MAX});
            if (it != active.end() && it->first - V[p] <= T) {
                if (dsu.unite(p, it->second) && --comps == 1) return true;
            }
            if (it != active.begin()) {
                auto it2 = prev(it);
                if (V[p] - it2->first <= T) {
                    if (dsu.unite(p, it2->second) && --comps == 1) return true;
                }
            }
            active.insert({V[p], p});
        }
        return comps == 1;
    };

    long long lo = -1;          // not connected
    long long hi = 2000000000LL; // connected (max Manhattan distance < 2e9)
    while (hi - lo > 1) {
        long long mid = lo + (hi - lo) / 2;
        if (connected(mid)) hi = mid;
        else lo = mid;
    }
    cout << hi / 2 << "\n";
    return 0;
}
