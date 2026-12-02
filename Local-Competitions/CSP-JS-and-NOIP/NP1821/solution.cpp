#include <bits/stdc++.h>
using namespace std;

// NP1821 Travel. The walk's first-visit edges form a spanning tree
// T (for m = n-1, T is the graph itself; for m = n, T is the graph
// minus one cycle edge), and the walk is a depth-first traversal
// of T: backtracking past a node whose T-subtree is unvisited
// would strand it, since a visited node can only be re-entered by
// backtracking from its own child. For a fixed tree, the
// lexicographically smallest DFS preorder starts at node 1 and
// always descends to the smallest unvisited neighbour: after any
// common prefix, every DFS continuation must next visit an
// unvisited neighbour of the deepest open ancestor, and the greedy
// choice is smallest at every step. For the unicyclic case,
// minimise over all cycle edges whose removal gives T.

vector<int> dfs_preorder(const vector<char> &bannedEdge,
                         const vector<pair<int,int>> &edges, int n) {
    vector<vector<int>> g(n + 1);
    for (int i = 0; i < (int)edges.size(); i++) {
        if (bannedEdge[i]) continue;
        int u = edges[i].first, v = edges[i].second;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    for (int i = 1; i <= n; i++) sort(g[i].begin(), g[i].end());
    vector<int> order;
    vector<char> vis(n + 1, 0);
    // iterative DFS with per-node neighbour index (recursive semantics)
    vector<int> st;
    vector<size_t> it(n + 1, 0);
    st.push_back(1);
    vis[1] = 1;
    order.push_back(1);
    while (!st.empty()) {
        int u = st.back();
        bool descended = false;
        while (it[u] < g[u].size()) {
            int v = g[u][it[u]++];
            if (!vis[v]) {
                vis[v] = 1;
                order.push_back(v);
                st.push_back(v);
                descended = true;
                break;
            }
        }
        if (!descended && it[u] >= g[u].size()) st.pop_back();
    }
    return order;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("travel.in", "r", stdin)) return 0;
    if (!freopen("travel.out", "w", stdout)) return 0;
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<pair<int,int>> edges;
    vector<vector<pair<int,int>>> adj(n + 1); // (neighbour, edge idx)
    for (int i = 0; i < m; i++) {
        int u, v; cin >> u >> v;
        edges.push_back({u, v});
        adj[u].push_back({v, i});
        adj[v].push_back({u, i});
    }
    vector<char> banned(m, 0);
    vector<int> best;
    if (m == n - 1) {
        best = dfs_preorder(banned, edges, n);
    } else {
        // find the unique cycle by leaf stripping
        vector<int> deg(n + 1);
        queue<int> q;
        vector<char> removed(n + 1, 0);
        for (int i = 1; i <= n; i++) {
            deg[i] = (int)adj[i].size();
            if (deg[i] <= 1) q.push(i);
        }
        while (!q.empty()) {
            int u = q.front(); q.pop();
            removed[u] = 1;
            for (auto [v, ei] : adj[u]) if (!removed[v]) {
                if (--deg[v] == 1) q.push(v);
            }
        }
        vector<int> cycleEdges;
        for (int i = 0; i < m; i++)
            if (!removed[edges[i].first] && !removed[edges[i].second])
                cycleEdges.push_back(i);
        bool first = true;
        for (int ei : cycleEdges) {
            banned[ei] = 1;
            vector<int> cand = dfs_preorder(banned, edges, n);
            banned[ei] = 0;
            if (first || cand < best) { best = cand; first = false; }
        }
    }
    for (int i = 0; i < n; i++) {
        if (i) cout << ' ';
        cout << best[i];
    }
    cout << '\n';
    return 0;
}
