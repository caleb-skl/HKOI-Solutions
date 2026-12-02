// M25AA Kowloon Walled City
// Find a trail from vertex 1 that cannot be extended and does not
// end at 1, or report -1.
//
// The end vertex t of such a trail has all its incident edges used
// and odd used-degree, so deg(t) must be odd; hence an Eulerian
// graph (all degrees even) gives -1. Conversely, let t be an
// odd-degree vertex at maximum distance from 1 (t != 1 exists:
// odd-degree vertices come in pairs). Build a subgraph H that
//   * contains every edge incident to t (the "star"), and
//   * has odd-degree set exactly {1, t},
// so an Eulerian trail of H from 1 to t is a maximal trail stuck
// at t. H \ star must be a T-join inside G - t for the terminal
// set S = {x : odd number of t-x edges} symmetric-difference {1}.
// That T-join exists component by component: in each component C
// of G - t, |S cap C| is even -- otherwise C would contain an
// odd-degree vertex farther from 1 than t (the number of
// odd-degree vertices in C has the same parity as the number of
// edges from t to C), contradicting the choice of t. A T-join in
// a spanning tree of C is found by the usual leaf-up parity rule.
// Hierholzer on H then gives the trail.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<int> U(M), V(M);
    vector<vector<pair<int,int>>> adj(N); // (to, edge id)
    vector<int> deg(N, 0);
    for (int i = 0; i < M; i++) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        U[i] = u; V[i] = v;
        adj[u].push_back({v, i});
        if (v != u) adj[v].push_back({u, i});
        deg[u]++; deg[v]++; // for a loop u==v both increments hit u: +2
    }
    bool anyOdd = false;
    for (int d : deg) if (d & 1) anyOdd = true;
    if (!anyOdd) {
        cout << -1 << "\n";
        return 0;
    }
    // BFS distances from vertex 0.
    vector<int> dist(N, -1);
    queue<int> q;
    dist[0] = 0; q.push(0);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (auto [to, eid] : adj[u]) if (dist[to] < 0) {
            dist[to] = dist[u] + 1;
            q.push(to);
        }
    }
    int t = -1;
    for (int v = 0; v < N; v++)
        if ((deg[v] & 1) && (t < 0 || dist[v] > dist[t])) t = v;
    // t != 0: dist[0] = 0 and some other odd vertex has dist >= 1.

    vector<char> inH(M, 0);
    vector<char> mParity(N, 0); // parity of #edges between t and x
    for (int i = 0; i < M; i++) {
        if (U[i] == t || V[i] == t) {
            inH[i] = 1; // the whole star of t
            int other = (U[i] == t) ? V[i] : U[i];
            if (other != t) mParity[other] ^= 1;
        }
    }
    // Terminal set S for the T-join: mParity, with vertex 0 toggled.
    vector<char> isTerm(N, 0);
    for (int v = 0; v < N; v++) if (v != t) isTerm[v] = mParity[v];
    isTerm[0] ^= 1;

    // Components of G - t; T-join on a spanning tree of each.
    vector<char> seen(N, 0);
    seen[t] = 1;
    vector<int> stack2, order;
    vector<int> par(N), parEdge(N);
    vector<int> sub(N, 0); // per-component accumulator; components are disjoint
    for (int start = 0; start < N; start++) {
        if (seen[start]) continue;
        // DFS spanning tree of this component.
        order.clear();
        stack2.clear();
        stack2.push_back(start);
        seen[start] = 1;
        par[start] = start; parEdge[start] = -1;
        while (!stack2.empty()) {
            int u = stack2.back(); stack2.pop_back();
            order.push_back(u);
            for (auto [to, eid] : adj[u]) {
                if (U[eid] == t || V[eid] == t) continue; // edge incident to t
                if (to == u) continue;                    // loop: useless for the tree
                if (!seen[to]) {
                    seen[to] = 1;
                    par[to] = u; parEdge[to] = eid;
                    stack2.push_back(to);
                }
            }
        }
        // Leaf-up parity: include parent edge iff subtree terminal count is odd.
        for (int i = (int)order.size() - 1; i >= 0; i--) {
            int u = order[i];
            int s = isTerm[u] ? 1 : 0;
            // children contributions were accumulated into sub[u]
            s += sub[u];
            if (u != start) {
                if (s & 1) inH[parEdge[u]] = 1;
                sub[par[u]] += s;
            }
        }
    }

    // Hierholzer on H from vertex 0.
    vector<vector<pair<int,int>>> hadj(N);
    vector<int> hdeg(N, 0);
    for (int i = 0; i < M; i++) if (inH[i]) {
        int u = U[i], v = V[i];
        hadj[u].push_back({v, i});
        if (v != u) hadj[v].push_back({u, i});
        hdeg[u]++; hdeg[v]++;
    }
    vector<char> used(M, 0);
    vector<size_t> ptr(N, 0);
    vector<int> vstack = {0}, estack;
    vector<int> trail;
    while (!vstack.empty()) {
        int u = vstack.back();
        while (ptr[u] < hadj[u].size() && used[hadj[u][ptr[u]].second]) ptr[u]++;
        if (ptr[u] == hadj[u].size()) {
            trail.push_back(u);
            vstack.pop_back();
        } else {
            auto [to, eid] = hadj[u][ptr[u]++];
            if (used[eid]) continue;
            used[eid] = 1;
            vstack.push_back(to);
        }
    }
    reverse(trail.begin(), trail.end());
    cout << trail.size() << "\n";
    for (size_t i = 0; i < trail.size(); i++) {
        if (i) cout << ' ';
        cout << trail[i] + 1;
    }
    cout << "\n";
    return 0;
}
