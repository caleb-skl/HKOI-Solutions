#include <bits/stdc++.h>
using namespace std;

// M2432 Travelling Merchant (C++20 function task). For a fixed
// leaf, write the merchant's profit by counting, for each item, its
// rank from the leaf: the item at node v taken as the k-th item
// contributes A_v if k <= L, and A_v - distW(v) otherwise, where
// distW(v) is the total edge weight from v up to the root (the tax
// terms telescope: carrying X items over edge e costs
// max(0, X - L) * W_e, and summing over edges turns the t-th item's
// tax into distW of its node for every rank t > L). So each leaf's
// best profit for every K is a knapsack-style DP along its root
// path, processing nodes from the leaf upward. A query is
// impossible iff some leaf's path holds fewer than K items;
// otherwise the answer is the minimum, over all leaves, of the
// leaf's maximised profit. init() precomputes these minima for all
// K (cost: sum over leaves of depth^2), after which queries are
// O(1).

static int n_;
static long long L_;
static vector<long long> ansForK; // index K -> minimum over leaves of best profit
static int minLeafDepth = INT_MAX;
static const long long NEG = (long long)-4e18;

void init(int N, int L, vector<int> A, vector<int> P, vector<int> W) {
    n_ = N; L_ = L;
    vector<vector<int>> children(N);
    vector<long long> distW(N, 0), Aval(N, 0);
    for (int v = 1; v < N; v++) {
        int p = P[v - 1];
        children[p].push_back(v);
        distW[v] = distW[p] + W[v - 1];
        Aval[v] = A[v - 1];
    }
    vector<int> depth(N, 0);
    vector<int> stack = {0};
    vector<int> parent(N, -1);
    vector<int> order = {0};
    for (size_t i = 0; i < order.size(); i++) {
        int u = order[i];
        for (int c : children[u]) { depth[c] = depth[u] + 1; parent[c] = u; order.push_back(c); }
    }
    vector<int> leaves;
    for (int v = 1; v < N; v++) if (children[v].empty()) leaves.push_back(v);
    if (leaves.empty()) { minLeafDepth = 0; ansForK.assign(1, NEG); return; }
    int maxDepth = 0;
    for (int lf : leaves) { minLeafDepth = min(minLeafDepth, depth[lf]); maxDepth = max(maxDepth, depth[lf]); }
    ansForK.assign(maxDepth + 1, NEG);
    vector<long long> best(maxDepth + 1, NEG);
    vector<int> path;
    vector<long long> f;
    for (int lf : leaves) {
        path.clear();
        for (int v = lf; v != 0; v = parent[v]) path.push_back(v); // leaf .. child of root
        int d = (int)path.size();
        f.assign(d + 1, NEG);
        f[0] = 0;
        for (int idx = 0; idx < d; idx++) {
            int v = path[idx];
            long long av = Aval[v];
            long long bv = av - distW[v];
            for (int k = idx + 1; k >= 1; k--) {
                if (f[k - 1] == NEG) continue;
                long long add = (k <= L_) ? av : bv;
                f[k] = max(f[k], f[k - 1] + add);
            }
        }
        for (int k = 1; k <= d; k++) best[k] = (best[k] == NEG) ? f[k] : min(best[k], f[k]);
    }
    ansForK = best;
}

variant<bool, long long> query(int K) {
    if (K > minLeafDepth || K >= (int)ansForK.size() || ansForK[K] == NEG) return false;
    return ansForK[K];
}

#ifdef LOCAL_TEST
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, L;
    if (!(cin >> N >> L)) return 0;
    vector<int> A(N - 1), P(N - 1), W(N - 1);
    for (int i = 0; i < N - 1; i++) cin >> A[i];
    for (int i = 0; i < N - 1; i++) cin >> P[i];
    for (int i = 0; i < N - 1; i++) cin >> W[i];
    init(N, L, A, P, W);
    int Q; cin >> Q;
    for (int i = 0; i < Q; i++) {
        int K; cin >> K;
        auto r = query(K);
        if (holds_alternative<bool>(r)) cout << "nil\n";
        else cout << get<long long>(r) << "\n";
    }
    return 0;
}
#endif
