// M1321 Going from u to v or from v to u?
// Yes iff for every pair of rooms x, y, x reaches y or y reaches x in
// the directed graph. Contracting SCCs gives a DAG; the property
// holds iff the condensation's reachability is a total order, which
// holds iff its topological order is unique, which holds iff Kahn's
// algorithm always has exactly one source available.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int N, M;
        cin >> N >> M;
        vector<vector<int>> adj(N), radj(N);
        vector<pair<int, int>> edges;
        edges.reserve(M);
        for (int i = 0; i < M; i++) {
            int u, v;
            cin >> u >> v;
            --u; --v;
            adj[u].push_back(v);
            radj[v].push_back(u);
            edges.emplace_back(u, v);
        }
        // Kosaraju, iterative
        vector<char> used(N, 0);
        vector<int> order;
        order.reserve(N);
        for (int s = 0; s < N; s++) {
            if (used[s]) continue;
            vector<pair<int, size_t>> st;
            st.emplace_back(s, 0);
            used[s] = 1;
            while (!st.empty()) {
                int v = st.back().first;
                size_t& k = st.back().second;
                if (k < adj[v].size()) {
                    int to = adj[v][k++];
                    if (!used[to]) {
                        used[to] = 1;
                        st.emplace_back(to, 0);
                    }
                } else {
                    order.push_back(v);
                    st.pop_back();
                }
            }
        }
        vector<int> comp(N, -1);
        int compCnt = 0;
        for (int i = N - 1; i >= 0; i--) {
            int s = order[i];
            if (comp[s] != -1) continue;
            vector<int> st = {s};
            comp[s] = compCnt;
            while (!st.empty()) {
                int v = st.back(); st.pop_back();
                for (int to : radj[v]) {
                    if (comp[to] == -1) {
                        comp[to] = compCnt;
                        st.push_back(to);
                    }
                }
            }
            compCnt++;
        }
        vector<int> indeg(compCnt, 0);
        for (auto& e : edges) {
            int cu = comp[e.first], cv = comp[e.second];
            if (cu != cv) indeg[cv]++;
        }
        queue<int> q;
        int avail = 0;
        for (int c = 0; c < compCnt; c++) {
            if (indeg[c] == 0) { q.push(c); avail++; }
        }
        bool ok = true;
        int processed = 0;
        vector<vector<int>> cadj(compCnt);
        for (auto& e : edges) {
            int cu = comp[e.first], cv = comp[e.second];
            if (cu != cv) cadj[cu].push_back(cv);
        }
        while (!q.empty()) {
            if (avail != 1) { ok = false; break; }
            int c = q.front(); q.pop();
            avail--;
            processed++;
            for (int nb : cadj[c]) {
                if (--indeg[nb] == 0) { q.push(nb); avail++; }
            }
        }
        if (processed != compCnt) ok = false;
        cout << (ok ? "Yes" : "No") << "\n";
    }
    return 0;
}
