#include <bits/stdc++.h>
using namespace std;

// M2313 LCM Graph. Complete graph on the vertices L..R, the edge
// (u, v) having weight lcm(u, v); output the weight of a minimum
// spanning tree modulo 1,000,000,007 (a single vertex needs 0).
//
// Boruvka's algorithm with implicit cheapest-edge generation.
// For a vertex v in component C and a divisor d of v, look at the
// smallest multiple u' of d in [L, R] lying outside C. If (v, u)
// is a cheapest edge leaving C and d = gcd(v, u), then u' <= u and
// gcd(u', v) >= d, so lcm(u', v) <= lcm(u, v): the cheapest edge
// leaving C is always of this form. For a fixed d, let f be the
// smallest multiple of d in [L, R] and s the smallest multiple of
// d outside f's component; then the smallest multiple of d
// outside comp(v) is f when comp(f) != comp(v) and s otherwise,
// so one scan over the multiples of d yields the d-candidate of
// every multiple v of d. Two distinct multiples of d in [L, R]
// force d <= R - L, hence scanning all d costs
// sum_d (number of multiples of d) = O((R - L) log (R - L)) per
// Boruvka round, and O(log N) rounds suffice.

struct DSU {
    vector<int> p, sz;
    DSU(int n = 0) { init(n); }
    void init(int n) {
        p.resize(n);
        sz.assign(n, 1);
        iota(p.begin(), p.end(), 0);
    }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a;
        sz[a] += sz[b];
        return true;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long Lll, Rll;
    if (!(cin >> Lll >> Rll)) return 0;
    if (Rll <= Lll) { // N == 1 (or empty): the MST has no edges
        cout << 0 << "\n";
        return 0;
    }
    int L = (int)Lll, R = (int)Rll; // values fit in 32 bits (<= 1e9)
    int N = R - L + 1;
    const long long MOD = 1000000007LL;
    const long long INF = (long long)4e18;
    DSU dsu(N);
    vector<int> comp(N);
    vector<long long> bestW(N, INF);
    vector<int> bestU(N), bestV(N), roots;
    roots.reserve(N);
    long long answer = 0;
    int components = N;
    while (components > 1) {
        for (int i = 0; i < N; i++) comp[i] = dsu.find(i);
        roots.clear();
        for (int i = 0; i < N; i++)
            if (comp[i] == i) {
                roots.push_back(i);
                bestW[i] = INF;
            }
        const int *cp = comp.data();
        // Candidate generation, one divisor class d at a time.
        for (int d = 1; d <= R - L; d++) {
            int m0 = (L + d - 1) / d * d; // smallest multiple of d >= L
            if (m0 + d > R) continue;     // fewer than two multiples
            int compF = cp[m0 - L];
            int s = -1; // first multiple of d outside compF's component
            for (int m = m0 + d; m <= R; m += d)
                if (cp[m - L] != compF) {
                    s = m;
                    break;
                }
            if (s == -1) continue; // all multiples in a single component
            int compS = cp[s - L];
            for (int m = m0; m <= R; m += d) {
                int cm = cp[m - L];
                int p, compP;
                if (cm == compF) {
                    p = s;
                    compP = compS;
                } else {
                    p = m0;
                    compP = compF;
                }
                // lcm(m, p) >= m and >= p, so a side whose best is
                // already <= that bound cannot improve: skip the gcd.
                bool canU = m < bestW[cm];
                bool canV = p < bestW[compP];
                if (!canU && !canV) continue;
                long long w = (long long)(m / std::gcd(m, p)) * p;
                if (w < bestW[cm]) {
                    bestW[cm] = w;
                    bestU[cm] = m - L;
                    bestV[cm] = p - L;
                }
                if (w < bestW[compP]) {
                    bestW[compP] = w;
                    bestU[compP] = m - L;
                    bestV[compP] = p - L;
                }
            }
        }
        int merged = 0;
        for (int r : roots) {
            if (bestW[r] == INF) continue;
            if (dsu.unite(bestU[r], bestV[r])) {
                answer += bestW[r] % MOD;
                if (answer >= (1LL << 60)) answer %= MOD;
                merged++;
            }
        }
        if (merged == 0) break; // cannot happen on a connected graph
        components -= merged;
    }
    cout << answer % MOD << "\n";
    return 0;
}
