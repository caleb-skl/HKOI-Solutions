#include <bits/stdc++.h>
using namespace std;
const long long MOD = 998244353;

// NP2013: every function is an affine map a -> mul * a + add
// (scalar mul, per-position add). Compute mul[j] for every
// function in reverse topological order of the call DAG.
// Then compute acc[j] = the total factor by which j's own
// operation is scaled by everything executed after it, summed
// over all executions of j: seed acc from the top-level
// sequence read backwards with a running suffix product, then
// propagate acc from callers to callees in topological order,
// weighting each call site by the product of the multipliers
// of the siblings called after it. Finally scale the array by
// the grand product and add Vj * acc[j] at Pj for type-1 j.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("call.in", "r", stdin)) return 0;
    if (!freopen("call.out", "w", stdout)) return 0;
    int n;
    if (!(cin >> n)) return 0;
    vector<long long> a(n + 1);
    for (int i = 1; i <= n; i++) { cin >> a[i]; a[i] %= MOD; }
    int m;
    cin >> m;
    vector<int> tp(m + 1);
    vector<long long> P(m + 1, 0), V(m + 1, 0);
    vector<vector<int>> calls(m + 1);
    vector<int> indeg(m + 1, 0);  // number of callers (with multiplicity-free edges for Kahn: use unique? no - count edges)
    vector<vector<int>> callers(m + 1);
    for (int j = 1; j <= m; j++) {
        cin >> tp[j];
        if (tp[j] == 1) {
            cin >> P[j] >> V[j];
        } else if (tp[j] == 2) {
            cin >> V[j];
        } else {
            int C;
            cin >> C;
            calls[j].resize(C);
            for (int t = 0; t < C; t++) {
                cin >> calls[j][t];
                callers[calls[j][t]].push_back(j);
            }
        }
    }
    int Q;
    cin >> Q;
    vector<int> seq(Q);
    for (int i = 0; i < Q; i++) cin >> seq[i];

    // topological order, callers before callees (Kahn on caller counts)
    vector<int> indeg2(m + 1, 0);
    for (int j = 1; j <= m; j++) indeg2[j] = (int)callers[j].size();
    vector<int> topo;
    topo.reserve(m);
    vector<int> stack;
    for (int j = 1; j <= m; j++) if (indeg2[j] == 0) stack.push_back(j);
    vector<int> tmp = indeg2;
    while (!stack.empty()) {
        int u = stack.back(); stack.pop_back();
        topo.push_back(u);
        for (int g : calls[u]) {
            if (--tmp[g] == 0) stack.push_back(g);
        }
    }
    // mul in reverse topological order
    vector<long long> mul(m + 1, 1);
    for (int idx = m - 1; idx >= 0; idx--) {
        int j = topo[idx];
        if (tp[j] == 2) mul[j] = V[j] % MOD;
        else if (tp[j] == 3) {
            long long p = 1;
            for (int g : calls[j]) p = p * mul[g] % MOD;
            mul[j] = p;
        } else mul[j] = 1;
    }
    // seed acc from the sequence, backwards
    vector<long long> acc(m + 1, 0);
    long long suffix = 1;
    for (int i = Q - 1; i >= 0; i--) {
        int f = seq[i];
        acc[f] = (acc[f] + suffix) % MOD;
        suffix = suffix * mul[f] % MOD;
    }
    long long grand = suffix;
    // propagate acc callers -> callees
    vector<long long> suf;  // per-function suffix products of child muls, rebuilt per node
    for (int idx = 0; idx < m; idx++) {
        int j = topo[idx];
        if (tp[j] != 3 || acc[j] == 0) continue;
        int C = calls[j].size();
        suf.assign(C + 1, 1);
        for (int t = C - 1; t >= 0; t--) suf[t] = suf[t + 1] * mul[calls[j][t]] % MOD;
        for (int t = 0; t < C; t++) {
            int g = calls[j][t];
            acc[g] = (acc[g] + acc[j] * suf[t + 1]) % MOD;
        }
    }
    for (int i = 1; i <= n; i++) a[i] = a[i] * grand % MOD;
    for (int j = 1; j <= m; j++)
        if (tp[j] == 1) a[P[j]] = (a[P[j]] + (V[j] % MOD) * acc[j]) % MOD;
    for (int i = 1; i <= n; i++) {
        if (i > 1) cout << ' ';
        cout << a[i] % MOD;
    }
    cout << "\n";
    return 0;
}
