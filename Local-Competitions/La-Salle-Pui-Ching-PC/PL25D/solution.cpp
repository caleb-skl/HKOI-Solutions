#include <bits/stdc++.h>
using namespace std;

// PL25D Diving Groupmates.
// Task j is handled iff some task sent AFTER j has PIC_j as a
// peanuter. Build the task graph j -> i iff PIC_j is a peanuter
// of i: a task fails iff all its out-neighbours precede it, so
// every sink SCC of this graph contributes at least one failure,
// and one failure per sink SCC is achievable -> max handled =
// M - (#sink SCCs). The order is built on the bipartite
// task/person graph (task j -> person PIC_j; person u -> tasks
// u peanuters) to avoid materialising |B_u| x |A_u| edges:
// SCCs and a topological component order come from the bipartite
// graph; inside a component, tasks are ordered by decreasing
// BFS distance to a root task r (r has an out-edge to a later
// component unless the component is a sink). For a non-root
// task j, the task after PIC_j on a shortest path to r is a
// later-sent task whose peanuters include PIC_j... precisely:
// dist(PIC_j) = dist(j) - 1 and PIC_j's next node towards r is
// a task in A_{PIC_j} at distance dist(j) - 2, hence later.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<int> PIC(M);
    for (int i = 0; i < M; i++) { cin >> PIC[i]; --PIC[i]; }
    vector<vector<int>> A(N); // A[u] = tasks u peanuters
    for (int i = 0; i < M; i++) {
        int Pi; cin >> Pi;
        for (int k = 0; k < Pi; k++) { int u; cin >> u; --u; A[u].push_back(i); }
    }
    vector<vector<int>> B(N); // B[u] = tasks whose PIC is u
    for (int j = 0; j < M; j++) B[PIC[j]].push_back(j);

    int V = M + N;
    vector<vector<int>> g(V), rg(V);
    auto addEdge = [&](int u, int v) { g[u].push_back(v); rg[v].push_back(u); };
    for (int j = 0; j < M; j++) addEdge(j, M + PIC[j]);
    for (int u = 0; u < N; u++) for (int i : A[u]) addEdge(M + u, i);

    // Kosaraju, iterative
    vector<char> used(V, 0);
    vector<int> order;
    order.reserve(V);
    vector<pair<int,int>> st;
    for (int s = 0; s < V; s++) if (!used[s]) {
        st.push_back({s, 0});
        used[s] = 1;
        while (!st.empty()) {
            int v = st.back().first, &idx = st.back().second;
            if (idx < (int)g[v].size()) {
                int to = g[v][idx++];
                if (!used[to]) { used[to] = 1; st.push_back({to, 0}); }
            } else { order.push_back(v); st.pop_back(); }
        }
    }
    vector<int> comp(V, -1);
    int C = 0;
    vector<int> stack2;
    for (int i = V - 1; i >= 0; i--) {
        int s = order[i];
        if (comp[s] != -1) continue;
        stack2.clear(); stack2.push_back(s); comp[s] = C;
        while (!stack2.empty()) {
            int v = stack2.back(); stack2.pop_back();
            for (int to : rg[v]) if (comp[to] == -1) { comp[to] = C; stack2.push_back(to); }
        }
        C++;
    }
    // condensation topo order (Kahn)
    vector<vector<int>> cg(C);
    vector<int> indeg(C, 0);
    for (int u = 0; u < V; u++)
        for (int v : g[u]) if (comp[u] != comp[v]) {
            cg[comp[u]].push_back(comp[v]);
            indeg[comp[v]]++;
        }
    vector<int> topo;
    topo.reserve(C);
    queue<int> q;
    for (int c = 0; c < C; c++) if (!indeg[c]) q.push(c);
    while (!q.empty()) {
        int c = q.front(); q.pop();
        topo.push_back(c);
        for (int d : cg[c]) if (--indeg[d] == 0) q.push(d);
    }
    // per-person set of A-components (sorted unique)
    vector<vector<int>> aComps(N);
    for (int u = 0; u < N; u++) {
        auto &v = aComps[u];
        v.reserve(A[u].size());
        for (int i : A[u]) v.push_back(comp[i]);
        sort(v.begin(), v.end());
        v.erase(unique(v.begin(), v.end()), v.end());
    }
    auto reachesOutside = [&](int u, int C0) {
        auto &v = aComps[u];
        return v.size() >= 2 || (v.size() == 1 && v[0] != C0);
    };
    // sink test per task-component
    vector<char> isSink(C, 1);
    vector<vector<int>> compTasks(C);
    for (int j = 0; j < M; j++) compTasks[comp[j]].push_back(j);
    for (int u = 0; u < N; u++) {
        if (aComps[u].empty()) continue;
        for (int j : B[u]) {
            int C0 = comp[j];
            if (reachesOutside(u, C0)) isSink[C0] = 0;
        }
    }
    vector<int> answer;
    answer.reserve(M);
    vector<int> dist(V);
    vector<int> bfs;
    for (int c : topo) {
        if (compTasks[c].empty()) continue;
        // choose root
        int root = compTasks[c][0];
        if (!isSink[c]) {
            for (int j : compTasks[c])
                if (reachesOutside(PIC[j], c)) { root = j; break; }
        }
        // BFS from root on reversed graph, restricted to component c
        fill(dist.begin(), dist.end(), -1);
        bfs.clear(); bfs.push_back(root); dist[root] = 0;
        for (size_t h = 0; h < bfs.size(); h++) {
            int v = bfs[h];
            for (int to : rg[v]) if (comp[to] == c && dist[to] == -1) {
                dist[to] = dist[v] + 1;
                bfs.push_back(to);
            }
        }
        auto &tasks = compTasks[c];
        sort(tasks.begin(), tasks.end(),
             [&](int x, int y) { return dist[x] > dist[y]; });
        for (int j : tasks) answer.push_back(j + 1);
    }
    for (int i = 0; i < M; i++) {
        if (i) cout << ' ';
        cout << answer[i];
    }
    cout << '\n';
    return 0;
}
