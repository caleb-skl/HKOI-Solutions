#include <bits/stdc++.h>
using namespace std;

// M2422 Cut Link Tree. Cutting K edges gives K+1 components; one
// node per component is chosen and all chosen nodes are merged into
// a single node A. For a component, choosing a centre never hurts:
// its internal contribution to the new diameter is its own diameter
// D_i (for any chosen node x, the two largest distances from x sum
// to at least D_i), and cross-component distances go through A, so
// with radii R_i = ceil(D_i / 2) the merged diameter is
// max(D_1, R_(1) + R_(2)) over the component diameters. This equals
// D_1, except it is D_1 + 1 when at least two components share the
// same odd maximum diameter D_1. So: let D* be the smallest D such
// that the tree can be split into exactly K+1 components of diameter
// at most D (a bottom-up greedy gives the minimum component count
// for a diameter bound, and any larger count up to N is reachable by
// splitting). If D* is even the answer is D*. If D* is odd, the
// answer is D* iff some split into K+1 components has at most one
// component of diameter exactly D* (the rest at most D*-1), decided
// by a two-mode greedy DP that allows one "special" component of
// diameter up to D*; otherwise the answer is D*+1.

int N, K;
vector<vector<int>> adj;

vector<int> bfs_dist(int s) {
    vector<int> dist(N, -1);
    vector<int> stack = {s};
    dist[s] = 0;
    for (size_t i = 0; i < stack.size(); i++) {
        int u = stack[i];
        for (int w : adj[u]) if (dist[w] < 0) { dist[w] = dist[u] + 1; stack.push_back(w); }
    }
    return stack.empty() ? dist : dist;
}
vector<int> parent_order(int root) {
    vector<int> parent(N, -1);
    vector<int> order;
    order.reserve(N);
    order.push_back(root);
    parent[root] = root;
    for (size_t i = 0; i < order.size(); i++) {
        int u = order[i];
        for (int w : adj[u]) if (parent[w] == -1) { parent[w] = u; order.push_back(w); }
    }
    return parent; // parent[root] = root; order is preorder
}

// minimum number of components with diameter <= D (greedy), root 0;
// early-stops once the count exceeds `cap`.
int cmin_greedy(int D, int cap) {
    vector<int> parent(N, -1);
    vector<int> order;
    order.reserve(N);
    order.push_back(0);
    parent[0] = 0;
    for (size_t i = 0; i < order.size(); i++) {
        int u = order[i];
        for (int w : adj[u]) if (parent[w] == -1) { parent[w] = u; order.push_back(w); }
    }
    vector<int> height(N, 0);
    long long count = 0;
    vector<int> hs;
    for (int oi = N - 1; oi >= 0; oi--) {
        int u = order[oi];
        hs.clear();
        for (int w : adj[u]) if (parent[w] == u) hs.push_back(height[w] + 1);
        sort(hs.begin(), hs.end(), greater<int>());
        size_t p = 0;
        while (p < hs.size() && hs[p] + (p + 1 < hs.size() ? hs[p + 1] : 0) > D) { count++; p++; }
        height[u] = (p < hs.size()) ? hs[p] : 0;
        if (count > cap) return (int)count;
    }
    return (int)(count + 1);
}

// For the tree rooted at `root`, compute for every node the greedy
// (closedCount, height) with diameter limit `limit` everywhere.
void solveN_all(int root, int limit, const vector<int> &parent, const vector<int> &order,
                vector<int> &cnt, vector<int> &h) {
    cnt.assign(N, 0);
    h.assign(N, 0);
    vector<int> hs;
    for (int oi = N - 1; oi >= 0; oi--) {
        int u = order[oi];
        hs.clear();
        long long total = 0;
        for (int w : adj[u]) if (parent[w] == u) { hs.push_back(h[w] + 1); total += cnt[w]; }
        sort(hs.begin(), hs.end(), greater<int>());
        size_t p = 0;
        while (p < hs.size() && hs[p] + (p + 1 < hs.size() ? hs[p + 1] : 0) > limit) { total++; p++; }
        cnt[u] = (int)total;
        h[u] = (p < hs.size()) ? hs[p] : 0;
    }
}

// Minimum number of components when the component containing `root`
// may have diameter up to L and all others at most L-1 (restricted
// two-mode greedy; children of special nodes are first evaluated in
// normal mode, then upgraded when beneficial and feasible).
int solveS_root(int root, int L) {
    vector<int> parent(N, -1);
    vector<int> order;
    order.reserve(N);
    order.push_back(root);
    parent[root] = root;
    for (size_t i = 0; i < order.size(); i++) {
        int u = order[i];
        for (int w : adj[u]) if (parent[w] == -1) { parent[w] = u; order.push_back(w); }
    }
    vector<int> nCnt, nH;
    solveN_all(root, L - 1, parent, order, nCnt, nH);
    vector<int> spCnt(N, 0), spH(N, 0);
    struct ChildInfo { int child, height, cnt; };
    vector<ChildInfo> cds;
    for (int oi = N - 1; oi >= 0; oi--) {
        int u = order[oi];
        cds.clear();
        long long total = 0;
        for (int w : adj[u]) if (parent[w] == u) {
            cds.push_back({w, nH[w] + 1, nCnt[w]});
            total += nCnt[w];
        }
        sort(cds.begin(), cds.end(), [](const ChildInfo &a, const ChildInfo &b) { return a.height > b.height; });
        // greedy include/cut with limit L (padded pair check)
        size_t p = 0;
        // we keep a suffix of cds as "included": cut from the front (largest)
        while (p < cds.size() && cds[p].height + (p + 1 < cds.size() ? cds[p + 1].height : 0) > L) { total++; p++; }
        // multiset of included heights for upgrade checks
        multiset<int> heights;
        for (size_t i = p; i < cds.size(); i++) heights.insert(cds[i].height);
        auto topTwoOk = [&]() {
            if (heights.size() < 2) return true;
            auto it = prev(heights.end());
            int a = *it; --it; int b = *it;
            return a + b <= L;
        };
        for (size_t i = p; i < cds.size(); i++) {
            int c = cds[i].child;
            int cs = spCnt[c], hs = spH[c];
            if (cs < cds[i].cnt && hs + 1 <= L) {
                auto it = heights.find(cds[i].height);
                heights.erase(it);
                heights.insert(hs + 1);
                if (topTwoOk()) {
                    total -= (cds[i].cnt - cs);
                    cds[i].height = hs + 1;
                    cds[i].cnt = cs;
                } else {
                    heights.erase(heights.find(hs + 1));
                    heights.insert(cds[i].height);
                }
            }
        }
        spCnt[u] = (int)total;
        spH[u] = heights.empty() ? 0 : *prev(heights.end());
    }
    return spCnt[root] + 1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!(cin >> N >> K)) return 0;
    adj.assign(N, {});
    for (int i = 0; i < N - 1; i++) {
        int U, V; cin >> U >> V; --U; --V;
        adj[U].push_back(V);
        adj[V].push_back(U);
    }
    if (N == 1) { cout << 0 << "\n"; return 0; }
    int target = K + 1;
    int lo = 0, hi = N - 1;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (cmin_greedy(mid, target) <= target) hi = mid;
        else lo = mid + 1;
    }
    int Dstar = lo;
    if (Dstar % 2 == 0) { cout << Dstar << "\n"; return 0; }
    // odd D*: try the refinement from a few candidate roots
    vector<int> d0 = bfs_dist(0);
    int a = max_element(d0.begin(), d0.end()) - d0.begin();
    vector<int> da = bfs_dist(a);
    int b = max_element(da.begin(), da.end()) - da.begin();
    vector<int> db = bfs_dist(b);
    int centre = 0;
    for (int i = 0; i < N; i++) if (max(da[i], db[i]) < max(da[centre], db[centre])) centre = i;
    int best = INT_MAX;
    for (int r : {a, b, centre}) best = min(best, solveS_root(r, Dstar));
    cout << (best <= target ? Dstar : Dstar + 1) << "\n";
    return 0;
}
