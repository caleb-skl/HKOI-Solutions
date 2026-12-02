#include <bits/stdc++.h>
using namespace std;

// PL25G Greedy Merchants.
// Fair pairs form a graph on the items; the answer for (u, v)
// is the graph distance. Structure used (see README):
//  * some shortest path is bitonic in C (first non-increasing,
//    then non-decreasing), so dist(u, v) = min over "bottoms" m
//    of asc(m, u) + asc(m, v), asc = distance using only
//    C-non-decreasing steps;
//  * asc(m, t) is computed by a greedy: from the current item,
//    jump to the neighbour with maximum V among those with
//    C in [C_cur, min(C_t, V_t)] (such items are the only ones
//    an ascending path to t can use);
//  * the bottom can be taken on the Pareto frontier of (C, V)
//    (items not dominated in C <= / V >=), or be u or v itself.
int N;
vector<long long> V, C;
vector<int> ordByC;   // item indices sorted by C
vector<int> posInC;   // position of each item in ordByC
vector<long long> sortedC;
vector<int> seg;      // segment tree of best item by (V desc, C desc, idx asc)

bool betterItem(int a, int b) { // is a a better jump target than b?
    if (b < 0) return true;
    if (V[a] != V[b]) return V[a] > V[b];
    if (C[a] != C[b]) return C[a] > C[b];
    return a < b;
}
void segBuild(int node, int l, int r) {
    if (l == r) { seg[node] = ordByC[l]; return; }
    int mid = (l + r) / 2;
    segBuild(node * 2, l, mid);
    segBuild(node * 2 + 1, mid + 1, r);
    seg[node] = betterItem(seg[node * 2], seg[node * 2 + 1]) ? seg[node * 2] : seg[node * 2 + 1];
}
vector<int> vis;
int visStamp = 1;
// best unvisited item in position range [ql, qr]
int findBest(int node, int l, int r, int ql, int qr) {
    if (r < ql || l > qr) return -1;
    if (ql <= l && r <= qr && vis[seg[node]] != visStamp) return seg[node];
    if (l == r) return -1; // the single item is visited
    int mid = (l + r) / 2;
    int left = findBest(node * 2, l, mid, ql, qr);
    int right = findBest(node * 2 + 1, mid + 1, r, ql, qr);
    if (left < 0) return right;
    if (right < 0) return left;
    return betterItem(left, right) ? left : right;
}
inline bool isEdge(int a, int b) { return C[b] <= V[a] && V[b] >= C[a]; }

// greedy ascending distance from a to b; -1 if the greedy dies
int ascent(int a, int b) {
    if (a == b) return 0;
    long long cap = min(C[b], V[b]);
    ++visStamp;
    int cur = a;
    vis[cur] = visStamp;
    int steps = 0;
    while (true) {
        if (isEdge(cur, b)) return steps + 1;
        long long X = min(cap, V[cur]);
        int l = lower_bound(sortedC.begin(), sortedC.end(), C[cur]) - sortedC.begin();
        int r = upper_bound(sortedC.begin(), sortedC.end(), X) - sortedC.begin() - 1;
        if (l > r) return -1;
        int j = findBest(1, 0, N - 1, l, r);
        if (j < 0 || V[j] < C[cur]) return -1;
        cur = j;
        vis[cur] = visStamp;
        if (++steps > N) return -1;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!(cin >> N)) return 0;
    V.resize(N); C.resize(N);
    for (int i = 0; i < N; i++) cin >> V[i];
    for (int i = 0; i < N; i++) cin >> C[i];
    ordByC.resize(N);
    iota(ordByC.begin(), ordByC.end(), 0);
    sort(ordByC.begin(), ordByC.end(), [](int a, int b) {
        if (C[a] != C[b]) return C[a] < C[b];
        if (V[a] != V[b]) return V[a] > V[b];
        return a < b;
    });
    posInC.assign(N, 0);
    sortedC.assign(N, 0);
    for (int p = 0; p < N; p++) { posInC[ordByC[p]] = p; sortedC[p] = C[ordByC[p]]; }
    seg.assign(4 * N, -1);
    segBuild(1, 0, N - 1);
    vis.assign(N, 0);
    // Pareto frontier in scan order (C ascending, V strictly increasing)
    vector<int> frontier;
    {
        long long mx = -1;
        for (int it : ordByC) if (V[it] > mx) { frontier.push_back(it); mx = V[it]; }
    }
    int Q;
    cin >> Q;
    while (Q--) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        if (isEdge(u, v)) { cout << 1 << '\n'; continue; }
        long long lim = min(C[u], C[v]);
        const int INF = 1e9;
        int ans = INF;
        auto tryBottom = [&](int m) {
            int d1 = ascent(m, u);
            if (d1 < 0) return;
            int d2 = ascent(m, v);
            if (d2 < 0) return;
            ans = min(ans, d1 + d2);
        };
        for (int m : frontier) {
            if (C[m] > lim) break;
            tryBottom(m);
            if (ans == 2) break;
        }
        if (ans != 2) { tryBottom(u); tryBottom(v); }
        cout << (ans == INF ? -1 : ans) << '\n';
    }
    return 0;
}
