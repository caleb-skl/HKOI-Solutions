// M1722 Least Digit Sum Multiple
// Dijkstra over residues mod N: appending digit d is an edge
// r -> (10r + d) mod N with cost d.  A path's key is
// (digit sum, length, digit string); the key is isotone under
// appending a digit (cost does not decrease, length grows, and
// lex order of equal-length prefixes is preserved), so the first
// time residue 0 is settled its string is the smallest positive
// multiple of N with the least possible digit sum.  Strings are
// stored as parent pointers into the settled-state tree (a trie:
// a state's string is its root path), so two candidate strings
// are compared by LCP = LCA depth via binary lifting.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long Nll;
    if (!(cin >> Nll)) return 0;
    int n = (int)Nll;
    const int ROOT = n;
    int S = n + 1;
    const long long INF = (1LL << 60);
    const int LOG = 22;
    vector<long long> dist(S, INF);
    vector<int> parent(S, -1), pdigit(S, -1), depth(S, 0);
    vector<char> settled(S, 0);
    vector<array<int, 22>> up(S);
    for (int i = 0; i < S; i++) up[i].fill(ROOT);

    auto liftTo = [&](int s, int targetDepth) {
        int diff = depth[s] - targetDepth;
        for (int k = 0; diff; k++, diff >>= 1)
            if (diff & 1) s = up[s][k];
        return s;
    };
    function<int(int, int)> lcpDepth = [&](int u, int v) -> int {
        if (u == v) return depth[u];
        if (depth[u] < depth[v]) swap(u, v);
        u = liftTo(u, depth[v]);
        if (u == v) return depth[u];
        for (int k = LOG - 1; k >= 0; k--) {
            if (up[u][k] != up[v][k]) {
                u = up[u][k];
                v = up[v][k];
            }
        }
        // u, v are now distinct children of the LCA
        return depth[u] - 1;
    };
    auto digitAt = [&](int s, int pos) -> int {
        int node = liftTo(s, pos + 1);
        return pdigit[node];
    };
    // compare strings str(p1)+d1 vs str(p2)+d2 with depth[p1]==depth[p2]
    // (equal total length); returns -1, 0, 1
    auto cmpStr = [&](int p1, int d1, int p2, int d2) -> int {
        if (p1 == p2) {
            if (d1 == d2) return 0;
            return d1 < d2 ? -1 : 1;
        }
        int l = lcpDepth(p1, p2);
        if (l < depth[p1]) {
            int c1 = digitAt(p1, l), c2 = digitAt(p2, l);
            if (c1 != c2) return c1 < c2 ? -1 : 1;
        }
        // parents have identical strings -> same residue -> same state,
        // already handled by p1 == p2; reaching here means d-compare
        if (d1 == d2) return 0;
        return d1 < d2 ? -1 : 1;
    };
    // full key compare of candidate (nd, np, ndig) vs stored best of state s
    auto candBetter = [&](long long nd, int np, int ndig, int s) -> bool {
        if (nd != dist[s]) return nd < dist[s];
        int nl = depth[np] + 1, ol = depth[parent[s]] + 1;
        if (nl != ol) return nl < ol;
        return cmpStr(np, ndig, parent[s], pdigit[s]) < 0;
    };

    // The PQ is ordered by (dist, length, state): (dist, length) is
    // extension-monotone, so Dijkstra settles those components
    // correctly; the string component only breaks ties between
    // paths to the SAME state and is resolved at relaxation time
    // by candBetter.  The first valid entry popped for a state
    // therefore carries that state's final best key.
    struct Entry2 {
        long long dist;
        int len;
        int state, par, dig;
        bool operator<(Entry2 const& o) const {
            if (dist != o.dist) return dist > o.dist;
            if (len != o.len) return len > o.len;
            return state > o.state;
        }
    };
    priority_queue<Entry2> pq;

    // settle ROOT
    dist[ROOT] = 0;
    parent[ROOT] = ROOT;
    depth[ROOT] = 0;
    settled[ROOT] = 1;
    for (int k = 0; k < LOG; k++) up[ROOT][k] = ROOT;

    auto relaxFrom = [&](int u, int dFrom) {
        int res = (u == ROOT) ? 0 : u;
        for (int d = dFrom; d <= 9; d++) {
            int r = (int)((10LL * res + d) % n);
            long long nd = dist[u] + d;
            if (settled[r]) continue;
            if (parent[r] == -1 || candBetter(nd, u, d, r)) {
                dist[r] = nd;
                parent[r] = u;
                pdigit[r] = d;
                depth[r] = depth[u] + 1;
                pq.push({nd, depth[r], r, u, d});
            }
        }
    };
    relaxFrom(ROOT, 1);

    int answerState = -1;
    while (!pq.empty()) {
        Entry2 e = pq.top();
        pq.pop();
        int s = e.state;
        if (settled[s]) continue;
        if (e.par != parent[s] || e.dig != pdigit[s] || e.dist != dist[s]) continue; // stale
        settled[s] = 1;
        up[s][0] = parent[s];
        for (int k = 1; k < LOG; k++) up[s][k] = up[ up[s][k - 1] ][k - 1];
        if (s == 0) { answerState = s; break; }
        relaxFrom(s, 0);
    }
    // reconstruct
    string out;
    for (int s = answerState; s != ROOT; s = parent[s]) out.push_back(char('0' + pdigit[s]));
    reverse(out.begin(), out.end());
    cout << out << "\n";
    return 0;
}
