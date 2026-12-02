// M23BC Cycling on Odd Cycle
// Find a directed cycle of odd length, or report none.
// Build the bipartite double cover: vertices (v, 0) and (v, 1),
// with an edge (u, p) -> (v, 1-p) for every road u -> v. A path
// from (v, 0) to (v, 1) projects to an odd closed walk at v, and
// conversely; by the parity-flip automorphism of the cover, the
// two copies of v are mutually reachable iff they lie in the
// same SCC. From an odd closed walk, repeatedly deleting even
// cycles (a stack reduction that keeps the walk's parity odd)
// leaves a simple odd cycle.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<vector<int>> g(2 * N), rg(2 * N);
    auto addEdge = [&](int u, int v) {
        g[u].push_back(v);
        rg[v].push_back(u);
    };
    for (int i = 0; i < M; i++) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        addEdge(2 * u, 2 * v + 1);
        addEdge(2 * u + 1, 2 * v);
    }
    int V = 2 * N;
    // Kosaraju, first pass: finishing order (iterative).
    vector<char> used(V, 0);
    vector<int> order;
    order.reserve(V);
    vector<int> st;
    vector<size_t> it;
    for (int s = 0; s < V; s++) {
        if (used[s]) continue;
        st.push_back(s); it.push_back(0);
        used[s] = 1;
        while (!st.empty()) {
            int v = st.back();
            size_t &i = it.back();
            if (i < g[v].size()) {
                int to = g[v][i++];
                if (!used[to]) {
                    used[to] = 1;
                    st.push_back(to); it.push_back(0);
                }
            } else {
                order.push_back(v);
                st.pop_back(); it.pop_back();
            }
        }
    }
    // Second pass: components on the reversed graph.
    vector<int> comp(V, -1);
    int cid = 0;
    vector<int> stack2;
    for (int i = V - 1; i >= 0; i--) {
        int s = order[i];
        if (comp[s] != -1) continue;
        stack2.push_back(s);
        comp[s] = cid;
        while (!stack2.empty()) {
            int v = stack2.back(); stack2.pop_back();
            for (int to : rg[v]) if (comp[to] == -1) {
                comp[to] = cid;
                stack2.push_back(to);
            }
        }
        cid++;
    }
    int start = -1;
    for (int v = 0; v < N; v++) {
        if (comp[2 * v] == comp[2 * v + 1]) { start = v; break; }
    }
    if (start == -1) {
        cout << "No\n";
        return 0;
    }
    // BFS from (start, 0) to (start, 1) in the double cover.
    vector<int> parent(V, -2);
    queue<int> q;
    parent[2 * start] = -1;
    q.push(2 * start);
    while (!q.empty()) {
        int v = q.front(); q.pop();
        if (v == 2 * start + 1) break;
        for (int to : g[v]) if (parent[to] == -2) {
            parent[to] = v;
            q.push(to);
        }
    }
    vector<int> walk;
    for (int v = 2 * start + 1; v != -1; v = parent[v]) walk.push_back(v / 2);
    reverse(walk.begin(), walk.end());  // closed walk at `start`, odd length
    // Stack reduction: delete even cycles, keep parity odd.
    vector<int> cyc;
    vector<int> pos(N, -1);
    for (int x : walk) {
        if (pos[x] == -1) {
            pos[x] = (int)cyc.size();
            cyc.push_back(x);
        } else {
            int p = pos[x];
            int cycLen = (int)cyc.size() - p;
            if (cycLen % 2 == 1) {
                cyc.erase(cyc.begin(), cyc.begin() + p);
                cout << "Yes\n" << cyc.size() << "\n";
                for (size_t i = 0; i < cyc.size(); i++)
                    cout << cyc[i] + 1 << (i + 1 == cyc.size() ? '\n' : ' ');
                return 0;
            }
            for (size_t i = p + 1; i < cyc.size(); i++) pos[cyc[i]] = -1;
            cyc.resize(p + 1);
        }
    }
    // The whole reduced stack is the odd cycle.
    cout << "Yes\n" << cyc.size() << "\n";
    for (size_t i = 0; i < cyc.size(); i++)
        cout << cyc[i] + 1 << (i + 1 == cyc.size() ? '\n' : ' ');
    return 0;
}
