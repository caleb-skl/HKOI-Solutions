// M2243 Yet Another RMQ
//
// build() is given a tree on vertices 1..N (N up to 1e5, edge weights
// up to 1e9); query(A, B) must return the maximum edge weight on the
// unique path between A and B (0 if A == B), for up to 1e5 queries.
//
// Standard binary lifting on the tree rooted at 1: depth[v], and for
// each k, up[k][v] = the ancestor 2^k steps above v and mx[k][v] =
// the maximum edge weight on that 2^k-step climb. build() fills the
// tables with an iterative BFS (no recursion, so a path graph of
// 1e5 vertices cannot overflow the stack) in O(N log N). query()
// lifts the deeper vertex to the common depth, then lifts both
// together until they meet at their LCA, tracking the maximum edge
// seen; O(log N) per query.
#include <bits/stdc++.h>
using namespace std;

namespace {

const int LOG = 17 + 1;  // 2^17 > 1e5

int n;
vector<vector<pair<int, int>>> adj;
vector<array<int, LOG>> up;
vector<array<int, LOG>> mx;
vector<int> depth_;

}  // namespace

void build(int N, int A[], int B[], int W[]) {
    n = N;
    adj.assign(n + 1, {});
    for (int i = 0; i < N - 1; i++) {
        adj[A[i]].push_back({B[i], W[i]});
        adj[B[i]].push_back({A[i], W[i]});
    }
    up.assign(n + 1, {});
    mx.assign(n + 1, {});
    depth_.assign(n + 1, 0);
    for (int v = 1; v <= n; v++) {
        up[v].fill(0);
        mx[v].fill(0);
    }
    if (n == 0) return;

    // Iterative BFS from the root (vertex 1).
    vector<int> parent(n + 1, 0);
    vector<int> order;
    order.reserve(n);
    order.push_back(1);
    parent[1] = 1;  // marks the root as visited; its parent is itself
    for (size_t head = 0; head < order.size(); head++) {
        int v = order[head];
        for (auto [to, w] : adj[v]) {
            if (parent[to] != 0) continue;
            parent[to] = v;
            depth_[to] = depth_[v] + 1;
            up[to][0] = v;
            mx[to][0] = w;
            order.push_back(to);
        }
    }
    up[1][0] = 1;
    mx[1][0] = 0;
    for (int k = 1; k < LOG; k++) {
        for (int v = 1; v <= n; v++) {
            int mid = up[v][k - 1];
            up[v][k] = up[mid][k - 1];
            mx[v][k] = max(mx[v][k - 1], mx[mid][k - 1]);
        }
    }
}

long long query(int A, int B) {
    int a = A, b = B;
    long long ans = 0;
    if (depth_[a] < depth_[b]) swap(a, b);
    // Lift a up to b's depth.
    int diff = depth_[a] - depth_[b];
    for (int k = 0; k < LOG; k++) {
        if (diff & (1 << k)) {
            ans = max(ans, (long long)mx[a][k]);
            a = up[a][k];
        }
    }
    if (a == b) return ans;
    // Lift both together, staying strictly below the LCA.
    for (int k = LOG - 1; k >= 0; k--) {
        if (up[a][k] != up[b][k]) {
            ans = max(ans, (long long)mx[a][k]);
            ans = max(ans, (long long)mx[b][k]);
            a = up[a][k];
            b = up[b][k];
        }
    }
    // One final step from each side into the LCA.
    ans = max(ans, (long long)mx[a][0]);
    ans = max(ans, (long long)mx[b][0]);
    return ans;
}
