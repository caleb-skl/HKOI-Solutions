// M2405 Bond Together
// Gatherings add a clique on an interval [l, r]; queries ask
// the graph distance between x and y (x < y).  The set of
// students within d friendships of x is always an interval
// [L_d, R_d], and its right end evolves independently:
// R_{d+1} = F(R_d) with F(p) = max(p, max{ r_j : l_j <= p })
// over all gatherings -- the greedy max-reach step.  So the
// distance is the number of iterations of F from x needed
// to reach y (or -1 at a fixpoint).  Online processing by
// sqrt decomposition on time: gatherings of past blocks
// form a static set with binary lifting on the functional
// graph of F restricted to gathering right ends (F(p) is
// found by binary search + prefix argmax over gatherings
// sorted by l).  Gatherings of the current block (at most B)
// are kept in a Fenwick tree for prefix maxima over l and a
// set of their l values; a query alternates between lifting
// stretches of F_old (valid while no block gathering can
// extend the reach) and single combined steps.
#include <bits/stdc++.h>
using namespace std;
const int INF_INT = 1e9;

struct StaticF {
    int G = 0;
    vector<int> L;      // gatherings sorted by l
    vector<int> R;      // their r
    vector<int> pref;   // pref[i] = argmax R over [0..i]
    int LOG = 20;
    vector<vector<int>> up; // up[k][j]
    void build(vector<pair<int, int>> gs) {
        sort(gs.begin(), gs.end());
        G = (int)gs.size();
        L.resize(G); R.resize(G); pref.resize(G);
        for (int i = 0; i < G; i++) { L[i] = gs[i].first; R[i] = gs[i].second; }
        for (int i = 0; i < G; i++) {
            if (i == 0) pref[i] = 0;
            else pref[i] = (R[i] > R[pref[i - 1]] ? i : pref[i - 1]);
        }
        up.assign(LOG, vector<int>(max(1, G), 0));
        for (int j = 0; j < G; j++) {
            auto [reach, idx] = f(R[j]);
            up[0][j] = (idx < 0 ? j : idx);
        }
        for (int k = 1; k < LOG; k++)
            for (int j = 0; j < G; j++) up[k][j] = up[k - 1][ up[k - 1][j] ];
    }
    // F(p): returns (reach, gathering index achieving it or -1)
    pair<int, int> f(int p) const {
        int idx = int(upper_bound(L.begin(), L.end(), p) - L.begin()) - 1;
        if (idx < 0) return {p, -1};
        int j = pref[idx];
        if (R[j] <= p) return {p, -1};
        return {R[j], j};
    }
};

struct FenwickMax {
    int n;
    vector<int> bit;
    FenwickMax(int n = 0) { init(n); }
    void init(int n_) { n = n_; bit.assign(n + 1, 0); }
    void update(int idx, int val) { for (; idx <= n; idx += idx & -idx) bit[idx] = max(bit[idx], val); }
    int query(int idx) const { int r = 0; for (; idx > 0; idx -= idx & -idx) r = max(r, bit[idx]); return r; }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, Q;
    if (!(cin >> N >> Q)) return 0;
    struct Ev { int t, a, b; };
    vector<Ev> ev(Q);
    for (int i = 0; i < Q; i++) cin >> ev[i].t >> ev[i].a >> ev[i].b;
    const int B = 700;
    vector<pair<int, int>> oldGs;
    oldGs.reserve(Q);
    StaticF st;
    st.build({});
    string out;
    int i = 0;
    vector<pair<int, int>> blockGs;
    while (i < Q) {
        int blockEnd = min(Q, i + B);
        blockGs.clear();
        FenwickMax fw(N + 2);
        set<int> blockLs;
        for (int j = i; j < blockEnd; j++) {
            auto [t, a, b] = ev[j];
            if (t == 1) {
                blockGs.push_back({a, b});
                fw.update(a, b);
                blockLs.insert(a);
            } else {
                int x = a, y = b;
                if (x > y) swap(x, y);
                // distance query
                auto trigMax = [&](int cur) { return fw.query(min(cur, N)); };
                auto nextTrigger = [&](int cur) -> int {
                    auto it = blockLs.upper_bound(cur);
                    return it == blockLs.end() ? INF_INT : *it;
                };
                int cur = x;
                long long steps = 0;
                int answer = -1;
                while (true) {
                    if (cur >= y) { answer = (int)steps; break; }
                    int fN = trigMax(cur);
                    auto [fO, fIdx] = st.f(cur);
                    if (fN <= cur && fO <= cur) { answer = -1; break; }
                    if (fN > cur) {
                        cur = max(fO, fN);
                        steps++;
                        continue;
                    }
                    // pure old stretch: one step, then lift while < limit
                    int T = nextTrigger(cur);
                    int limit = min(y, T);
                    cur = fO;
                    steps++;
                    int gj = fIdx; // gathering index of cur (valid: fO > cur)
                    if (gj >= 0) {
                        for (int k = st.LOG - 1; k >= 0; k--) {
                            int cand = st.up[k][gj];
                            if (st.R[cand] < limit) {
                                gj = cand;
                                steps += (1LL << k);
                            }
                        }
                        cur = st.R[gj];
                    }
                }
                out += to_string(answer);
                out += '\n';
            }
        }
        for (auto& g : blockGs) oldGs.push_back(g);
        st.build(oldGs);
        i = blockEnd;
    }
    cout << out;
    return 0;
}
