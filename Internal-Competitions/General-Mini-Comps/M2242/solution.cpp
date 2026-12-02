// M2242 Natural Disaster
//
// check_validity() is given a connected undirected graph on cities
// 1..N (N, M, Q up to 2e5); road i joins X[i] and Y[i] and may be
// traversed at most W[i] times (W[i] >= 1). Each plan j asks whether
// a round trip U[j] -> V[j] -> U[j] exists with the road capacities
// reset for that plan; A[j] must be 1 iff such a trip exists.
//
// A round trip is two U-V paths (out and back) whose combined use of
// road i is at most W[i]. Two paths use any road at most twice, so
// only min(W[i], 2) matters, and feasibility is exactly a U-V flow of
// value 2 with capacities min(W[i], 2). By the max-flow/min-cut
// theorem the plan fails iff some U-V cut has capacity < 2. Every
// capacity is at least 1 and the graph is connected, so a cut of
// capacity < 2 is a single road of capacity 1 whose removal
// disconnects U from V -- that is, a bridge with W[i] == 1.
//
// Hence: find all bridges (iterative Tarjan lowlink -- an explicit
// stack, because a recursive DFS could overflow at depth 2e5),
// delete the bridges with W[i] == 1, and answer 1 iff U[j] and V[j]
// lie in the same connected component of the remaining graph, which
// a DSU built over all surviving roads answers in almost O(1) per
// plan. Total O(N + M + Q).
#include <vector>
#include <algorithm>
#include <utility>
using namespace std;

namespace {

struct DSU {
    vector<int> p, r;
    DSU() {}
    explicit DSU(int n) : p(n + 1), r(n + 1, 0) {
        for (int i = 1; i <= n; i++) p[i] = i;
    }
    int find(int x) {
        int root = x;
        while (p[root] != root) root = p[root];
        while (p[x] != x) { int nxt = p[x]; p[x] = root; x = nxt; }
        return root;
    }
    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;
        if (r[a] < r[b]) swap(a, b);
        p[b] = a;
        if (r[a] == r[b]) r[a]++;
    }
};

}  // namespace

vector<bool> check_validity(int N, int M, int Q, vector<int> X, vector<int> Y,
                            vector<int> W, vector<int> U, vector<int> V) {
    // Adjacency lists with road indices.
    vector<vector<pair<int, int>>> adj(N + 1);
    for (int i = 0; i < M; i++) {
        adj[X[i]].push_back({Y[i], i});
        adj[Y[i]].push_back({X[i], i});
    }

    // Iterative DFS computing disc[]/low[] and marking bridges.
    vector<int> disc(N + 1, 0), low(N + 1, 0);
    vector<char> isBridge(M, 0);
    int timer = 0;
    struct Frame { int v, parent, parentEdge; size_t idx; };
    vector<Frame> st;
    for (int start = 1; start <= N; start++) {
        if (disc[start] != 0) continue;
        disc[start] = low[start] = ++timer;
        st.push_back({start, 0, -1, 0});
        while (!st.empty()) {
            Frame &f = st.back();
            int v = f.v;
            if (f.idx < adj[v].size()) {
                auto [to, eid] = adj[v][f.idx++];
                if (eid == f.parentEdge) continue;
                if (disc[to] != 0) {
                    // Back edge to an ancestor.
                    low[v] = min(low[v], disc[to]);
                } else {
                    disc[to] = low[to] = ++timer;
                    st.push_back({to, v, eid, 0});
                }
            } else {
                // All neighbours processed: propagate low[] to the
                // parent and test the bridge condition.
                st.pop_back();
                if (f.parent != 0) {
                    int p = f.parent;
                    low[p] = min(low[p], low[v]);
                    if (low[v] > disc[p]) isBridge[f.parentEdge] = 1;
                }
            }
        }
    }

    // Keep every road except the bridges with W[i] == 1.
    DSU dsu(N);
    for (int i = 0; i < M; i++) {
        if (isBridge[i] && W[i] == 1) continue;
        dsu.unite(X[i], Y[i]);
    }

    vector<bool> A(Q);
    for (int j = 0; j < Q; j++) A[j] = (dsu.find(U[j]) == dsu.find(V[j]));
    return A;
}
