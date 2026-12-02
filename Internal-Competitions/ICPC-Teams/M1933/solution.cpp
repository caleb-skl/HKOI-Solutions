// M1933 Almost Complete Graph
// Count vertex subsets whose induced subgraph misses exactly
// one edge. Only the D <= 20 missing pairs matter: a subset is
// valid iff it contains exactly one missing pair completely
// and no other. Vertices untouched by any missing pair are
// free (factor 2^F). For each missing pair e = (a, b), the
// other chosen special vertices must avoid the neighbourhoods
// of a and b and form an independent set in the remaining
// missing graph (at most 19 edges), counted by
// inclusion-exclusion over its edges.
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
    int N, D;
    if (!(cin >> N >> D)) return 0;
    vector<pair<int,int>> miss;
    vector<int> verts;
    for (int i = 0; i < D; i++) {
        int a, b;
        cin >> a >> b;
        miss.push_back({a, b});
        verts.push_back(a);
        verts.push_back(b);
    }
    sort(verts.begin(), verts.end());
    verts.erase(unique(verts.begin(), verts.end()), verts.end());
    int S = (int)verts.size();
    auto idx = [&](int v) { return (int)(lower_bound(verts.begin(), verts.end(), v) - verts.begin()); };
    vector<pair<int,int>> E;
    vector<vector<int>> nbr(S);
    for (auto& e : miss) {
        int a = idx(e.first), b = idx(e.second);
        E.push_back({a, b});
        nbr[a].push_back(b);
        nbr[b].push_back(a);
    }
    vector<long long> pow2(N + 1);
    pow2[0] = 1;
    for (int i = 1; i <= N; i++) pow2[i] = pow2[i - 1] * 2 % MOD;
    long long total = 0;
    vector<char> forbidden(S);
    for (auto& e : E) {
        int a = e.first, b = e.second;
        fill(forbidden.begin(), forbidden.end(), 0);
        forbidden[a] = forbidden[b] = 1;
        for (int x : nbr[a]) forbidden[x] = 1;
        for (int x : nbr[b]) forbidden[x] = 1;
        vector<int> R;
        vector<int> pos(S, -1);
        for (int v = 0; v < S; v++) if (!forbidden[v]) { pos[v] = (int)R.size(); R.push_back(v); }
        int r = (int)R.size();
        vector<pair<int,int>> RE;
        for (auto& e2 : E) {
            if (pos[e2.first] >= 0 && pos[e2.second] >= 0) RE.push_back({pos[e2.first], pos[e2.second]});
        }
        int m = (int)RE.size();
        // Inclusion-exclusion over the edges of H[R].
        long long isCount = 0;
        vector<unsigned long long> vmask(1 << m, 0);
        for (int mask = 1; mask < (1 << m); mask++) {
            int bbit = __builtin_ctz((unsigned)mask);
            int prev = mask ^ (1 << bbit);
            vmask[mask] = vmask[prev] | (1ULL << RE[bbit].first) | (1ULL << RE[bbit].second);
        }
        for (int mask = 0; mask < (1 << m); mask++) {
            int used = __builtin_popcountll(vmask[mask]);
            long long term = pow2[r - used];
            if (__builtin_popcount((unsigned)mask) % 2 == 0) isCount = (isCount + term) % MOD;
            else isCount = (isCount - term + MOD) % MOD;
        }
        total = (total + isCount) % MOD;
    }
    cout << pow2[N - S] * total % MOD << "\n";
    return 0;
}
