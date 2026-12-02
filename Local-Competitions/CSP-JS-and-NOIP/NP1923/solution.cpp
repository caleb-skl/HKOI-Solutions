// NP1923 - Tree Centroid (HKOI / NOIP)
// For every edge, cutting it splits the tree in two; the edge's
// weight is the sum of the labels of the centroids (one or two)
// of the two resulting trees. Output the sum of all weights.
//
// Root the tree at 1. For edge (parent[c], c) the two sides are
// subtree(c) and its complement. Centroids are located by
// walking towards the heavy part; the walk only moves while a
// part exceeds half the component, and the part sizes are
// monotone along heavy paths (for the down walk) and along
// ancestor chains (for the complement's up walk), so binary
// lifting makes each walk O(log n). A second centroid exists
// iff some part equals exactly half the component size.
#include <bits/stdc++.h>
using namespace std;

const int LOG = 20;

int n;
vector<vector<int>> adj;
vector<int> parent_, depth_, subSize_, heavy_;
vector<int> topArg_;          // child with largest subtree
vector<int> topVal_, secondVal_;
int upTbl[LOG][300005 + 5];
int hjump[LOG][300005 + 5];

int jumpUp(int v, int steps) {
    for (int k = 0; steps && v > 0; k++, steps >>= 1)
        if (steps & 1) v = upTbl[k][v];
    return v;
}
// child of ancestor anc on the path down to descendant desc
int pathChild(int anc, int desc) {
    return jumpUp(desc, depth_[desc] - depth_[anc] - 1);
}

// Walk down the heavy path from `start` inside a component of
// size `total` whose intersection with subtree(start) is the
// whole subtree(start); returns a centroid of the component.
int heavyWalk(int start, long long total) {
    int cur = start;
    for (int k = LOG - 1; k >= 0; k--) {
        int nxt = hjump[k][cur];
        if (nxt != -1 && (long long)subSize_[nxt] * 2 > total) cur = nxt;
    }
    return cur;
}

// Given centroid z of a component of size `total`, and the list
// of (part size, neighbour) candidates, add the second centroid
// if some part equals total/2.
long long finishCentroid(int z, long long total,
                         vector<pair<long long, int>> parts) {
    long long sum = z;
    for (auto &pr : parts) {
        if (pr.first * 2 == total && pr.second > 0) { sum += pr.second; break; }
    }
    return sum;
}

long long subtreeCentroidSum(int c) {
    long long total = subSize_[c];
    int z = heavyWalk(c, total);
    vector<pair<long long, int>> parts;
    if (heavy_[z] != -1) parts.push_back({subSize_[heavy_[z]], heavy_[z]});
    if (z != c) parts.push_back({(long long)subSize_[c] - subSize_[z], parent_[z]});
    return finishCentroid(z, total, parts);
}

// parts of A \ {z} for z in the complement component of subtree(c),
// excluding the child parts handled by the caller.
long long complementCentroidSum(int c) {
    long long sz = subSize_[c];
    long long total = (long long)n - sz;
    int p = parent_[c];
    long long thresh = (long long)n + sz;   // move up while 2*subSize < thresh
    // Step 1: curStar = first ancestor of p (incl. p) whose up
    // part n - subSize <= total/2.
    int curStar;
    if (2LL * subSize_[p] >= thresh) {
        curStar = p;
    } else {
        int y = p;
        for (int k = LOG - 1; k >= 0; k--) {
            int anc = upTbl[k][y];
            if (anc != 0 && 2LL * subSize_[anc] < thresh) y = anc;
        }
        curStar = parent_[y];
    }
    int d = pathChild(curStar, c);
    long long pathPart = (long long)subSize_[d] - sz;
    long long sideMax = (topArg_[curStar] == d) ? secondVal_[curStar] : topVal_[curStar];
    int sideArg = -1;
    if (sideMax > 0) {
        // find the arg child achieving sideMax (not d)
        for (int w : adj[curStar]) if (parent_[w] == curStar && w != d && subSize_[w] == sideMax) { sideArg = w; break; }
    }
    auto veerFinish = [&](int w) -> long long {
        int z = heavyWalk(w, total);
        vector<pair<long long, int>> parts;
        if (heavy_[z] != -1) parts.push_back({subSize_[heavy_[z]], heavy_[z]});
        if (z != w) parts.push_back({total - subSize_[z], parent_[z]});
        return finishCentroid(z, total, parts);
    };
    if (pathPart * 2 > total) {
        // Step 3: descend the path region from d towards p.
        // P(y): 2*subSize[y] > n + sz. Find highest P-false node y
        // on c's ancestor chain with depth > depth[d]; x* = parent[y].
        int y = c;
        for (int k = LOG - 1; k >= 0; k--) {
            int anc = upTbl[k][y];
            if (anc != 0 && depth_[anc] > depth_[d] && 2LL * subSize_[anc] <= thresh) y = anc;
        }
        int xs = parent_[y];
        long long sideMax2 = (topArg_[xs] == y) ? secondVal_[xs] : topVal_[xs];
        int sideArg2 = -1;
        if (sideMax2 > 0) {
            for (int w : adj[xs]) if (parent_[w] == xs && w != y && subSize_[w] == sideMax2) { sideArg2 = w; break; }
        }
        if (sideMax2 * 2 > total) return veerFinish(sideArg2);
        vector<pair<long long, int>> parts;
        parts.push_back({(long long)n - subSize_[xs], parent_[xs]});
        parts.push_back({(long long)subSize_[y] - sz, y});
        if (sideArg2 != -1) parts.push_back({sideMax2, sideArg2});
        return finishCentroid(xs, total, parts);
    }
    if (sideMax * 2 > total) return veerFinish(sideArg);
    vector<pair<long long, int>> parts;
    parts.push_back({(long long)n - subSize_[curStar], parent_[curStar]});
    parts.push_back({pathPart, d});
    if (sideArg != -1) parts.push_back({sideMax, sideArg});
    return finishCentroid(curStar, total, parts);
}

long long solveOne(int n_) {
    n = n_;
    parent_.assign(n + 1, 0);
    depth_.assign(n + 1, 0);
    subSize_.assign(n + 1, 1);
    heavy_.assign(n + 1, -1);
    topArg_.assign(n + 1, -1);
    topVal_.assign(n + 1, 0);
    secondVal_.assign(n + 1, 0);
    if (n == 1) return 0;
    // iterative DFS from root 1
    vector<int> order;
    order.reserve(n);
    vector<int> st;
    st.push_back(1);
    parent_[1] = -1;
    upTbl[0][1] = 0;
    while (!st.empty()) {
        int u = st.back(); st.pop_back();
        order.push_back(u);
        for (int w : adj[u]) if (w != parent_[u]) {
            parent_[w] = u;
            depth_[w] = depth_[u] + 1;
            upTbl[0][w] = u;
            st.push_back(w);
        }
    }
    for (int k = 1; k < LOG; k++) {
        upTbl[k][0] = 0;
        for (int v = 1; v <= n; v++) {
            int mid = upTbl[k - 1][v];
            upTbl[k][v] = mid ? upTbl[k - 1][mid] : 0;
        }
    }
    // post-order: subtree sizes, heavy child, top-two
    for (int i = n - 1; i >= 0; i--) {
        int u = order[i];
        int best = -1, bestVal = 0, second = 0;
        for (int w : adj[u]) if (parent_[w] == u) {
            subSize_[u] += subSize_[w];
            if (subSize_[w] > bestVal) { second = bestVal; bestVal = subSize_[w]; best = w; }
            else if (subSize_[w] > second) { second = subSize_[w]; }
        }
        heavy_[u] = best;
        topArg_[u] = best;
        topVal_[u] = bestVal;
        secondVal_[u] = second;
    }
    for (int v = 1; v <= n; v++) hjump[0][v] = heavy_[v];
    for (int k = 1; k < LOG; k++)
        for (int v = 1; v <= n; v++) {
            int mid = hjump[k - 1][v];
            hjump[k][v] = (mid == -1) ? -1 : hjump[k - 1][mid];
        }
    __int128 ans = 0;
    for (int c = 2; c <= n; c++) {
        ans += subtreeCentroidSum(c);
        ans += complementCentroidSum(c);
    }
    return (long long)ans;
}

int main() {
    if (!freopen("centroid.in", "r", stdin)) return 0;
    if (!freopen("centroid.out", "w", stdout)) return 0;
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int nn;
        cin >> nn;
        adj.assign(nn + 1, {});
        for (int i = 0; i < nn - 1; i++) {
            int x, y;
            cin >> x >> y;
            adj[x].push_back(y);
            adj[y].push_back(x);
        }
        long long ans = solveOne(nn);
        cout << ans << "\n";
    }
    return 0;
}
