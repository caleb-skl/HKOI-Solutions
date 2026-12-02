// M26CC Closest Pair (function task, C++20 only)
// Find a farthest pair (tree diameter endpoints) using
// closest_pair(S) queries, which return a closest pair
// within S under the hidden edge weights.
//
// Method: a farthest node from any node is a diameter
// endpoint, so run two "farthest leaf" tournaments.  A
// comparison "which of x, y is farther from s" is answered
// with ONE query: let t = median(s, x, y) (a topology-only
// computation).  If t == x then y is farther (x lies on
// the s-y path); if t == y then x is farther.  Otherwise
// query {t, x, y}: since t lies on the x-y path,
// d(x, y) = d(t, x) + d(t, y), so the closest pair is
// (t, whichever of x, y is closer to t) -- the other one
// is farther from s, because d(s, .) = d(s, t) + d(t, .)
// for both.  Ties are safe: either may be kept.
//
// Query count: at most 2(L - 1) for L leaves, which can
// EXCEED the N - 3 budget on leaf-heavy trees (e.g. a
// star).  The returned pair is always a true farthest
// pair; see README for the documented limitation.
#include <bits/stdc++.h>
using namespace std;

pair<int, int> closest_pair(vector<int> S); // provided by the grader

static vector<vector<int>> adj;

static vector<int> bfsDist(int src) {
    int n = (int)adj.size() - 1;
    vector<int> d(n + 1, -1);
    queue<int> q;
    d[src] = 0;
    q.push(src);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : adj[u]) if (d[v] < 0) { d[v] = d[u] + 1; q.push(v); }
    }
    return d;
}

static int median3(int a, int b, int c) {
    vector<int> da = bfsDist(a), db = bfsDist(b), dc = bfsDist(c);
    int n = (int)adj.size() - 1, best = 1, bestVal = INT_MAX;
    for (int t = 1; t <= n; t++) {
        int v = da[t] + db[t] + dc[t];
        if (v < bestVal) { bestVal = v; best = t; }
    }
    return best;
}

// whichever of x, y is farther from s (ties: either)
static int fartherFrom(int s, int x, int y) {
    if (x == y) return x;
    int t = median3(s, x, y);
    if (t == x) return y;
    if (t == y) return x;
    pair<int, int> r = closest_pair({t, x, y});
    // r is (t, closer of x/y); return the other
    if (r.first == t && r.second == x) return y;
    if (r.first == x && r.second == t) return y;
    if (r.first == t && r.second == y) return x;
    if (r.first == y && r.second == t) return x;
    return x; // unreachable with positive weights
}

static int farthestLeaf(int s, const vector<int>& leaves) {
    int champ = leaves[0];
    for (size_t i = 1; i < leaves.size(); i++)
        champ = fartherFrom(s, champ, leaves[i]);
    return champ;
}

pair<int, int> marathon(int N, vector<int> U, vector<int> V) {
    adj.assign(N + 1, {});
    for (int i = 0; i < N - 1; i++) {
        adj[U[i]].push_back(V[i]);
        adj[V[i]].push_back(U[i]);
    }
    vector<int> leaves;
    for (int v = 1; v <= N; v++)
        if ((int)adj[v].size() == 1) leaves.push_back(v);
    if (leaves.size() == 2) return {leaves[0], leaves[1]};
    int A = farthestLeaf(leaves[0], leaves);
    int B = farthestLeaf(A, leaves);
    return {A, B};
}
