// M1763 Command Centres
// Choose a set of facilities to attack maximising (rewards -
// costs).  Facilities are attacked one at a time, and a
// facility can only be attacked once every facility protecting
// it is down -- and protectors that are never attacked stand
// forever.  So the attacked set must (a) be closed under
// protectors and (b) induce an acyclic protection graph (a
// valid attack order must exist).  A closed set contains
// either all or none of each strongly connected component,
// and a component with a directed cycle can never be attacked
// at all; everything such a component protects (transitively)
// is then excluded too.  The remaining instance is a maximum
// weight closure of a DAG, solved by one min cut (source ->
// positive-weight nodes, negative-weight nodes -> sink,
// infinite-capacity arcs j -> i for "i protects j").
#include <bits/stdc++.h>
using namespace std;

struct Dinic {
    struct Edge { int to; long long cap; int rev; };
    int N;
    vector<vector<Edge>> G;
    vector<int> level, it;
    Dinic(int n): N(n), G(n), level(n), it(n) {}
    void addEdge(int fr, int to, long long cap) {
        Edge a{to, cap, (int)G[to].size()};
        Edge b{fr, 0, (int)G[fr].size()};
        G[fr].push_back(a);
        G[to].push_back(b);
    }
    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        queue<int> q;
        level[s] = 0; q.push(s);
        while (!q.empty()) {
            int v = q.front(); q.pop();
            for (auto& e : G[v]) if (e.cap > 0 && level[e.to] < 0) {
                level[e.to] = level[v] + 1;
                q.push(e.to);
            }
        }
        return level[t] >= 0;
    }
    long long dfs(int v, int t, long long f) {
        if (v == t) return f;
        for (int& i = it[v]; i < (int)G[v].size(); i++) {
            Edge& e = G[v][i];
            if (e.cap > 0 && level[v] < level[e.to]) {
                long long d = dfs(e.to, t, min(f, e.cap));
                if (d > 0) {
                    e.cap -= d;
                    G[e.to][e.rev].cap += d;
                    return d;
                }
            }
        }
        return 0;
    }
    long long maxflow(int s, int t) {
        long long flow = 0, INF = (1LL << 60);
        while (bfs(s, t)) {
            fill(it.begin(), it.end(), 0);
            long long f;
            while ((f = dfs(s, t, INF)) > 0) flow += f;
        }
        return flow;
    }
};

int main() {
    if (!freopen("command.in", "r", stdin)) return 0;
    freopen("command.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    int V = N + M;
    vector<long long> w(V);
    for (int i = 0; i < V; i++) {
        long long x;
        cin >> x;
        w[i] = (i < N) ? -x : x;
    }
    vector<vector<int>> a(V, vector<int>(V));
    for (int i = 0; i < V; i++)
        for (int j = 0; j < V; j++) cin >> a[i][j];
    // strongly connected components of the "protects" graph
    // (edge i -> j iff a[i][j] == 1), via Floyd-Warshall reachability
    vector<vector<int>> reach(V, vector<int>(V, 0));
    for (int i = 0; i < V; i++) {
        reach[i][i] = 1;
        for (int j = 0; j < V; j++) reach[i][j] = reach[i][j] || a[i][j];
    }
    for (int k = 0; k < V; k++)
        for (int i = 0; i < V; i++) if (reach[i][k])
            for (int j = 0; j < V; j++) reach[i][j] = reach[i][j] || reach[k][j];
    vector<int> comp(V, -1);
    int nc = 0;
    for (int i = 0; i < V; i++) if (comp[i] < 0) {
        for (int j = 0; j < V; j++)
            if (reach[i][j] && reach[j][i]) comp[j] = nc;
        nc++;
    }
    vector<int> compSize(nc, 0);
    for (int c : comp) compSize[c]++;
    // components with a cycle (size > 1; a[i][i] = 0) can never be
    // attacked; everything they protect transitively is out too
    vector<char> out(V, 0);
    queue<int> qq;
    for (int i = 0; i < V; i++) if (compSize[comp[i]] > 1 && !out[i]) {
        out[i] = 1;
        qq.push(i);
    }
    while (!qq.empty()) {
        int u = qq.front(); qq.pop();
        for (int j = 0; j < V; j++) if (a[u][j] && !out[j]) {
            out[j] = 1;
            qq.push(j);
        }
    }
    int SRC = V, SNK = V + 1;
    Dinic dinic(V + 2);
    long long totalPos = 0;
    long long totalAbs = 0;
    for (int i = 0; i < V; i++) if (!out[i]) {
        totalAbs += llabs(w[i]);
        if (w[i] > 0) {
            dinic.addEdge(SRC, i, w[i]);
            totalPos += w[i];
        } else if (w[i] < 0) {
            dinic.addEdge(i, SNK, -w[i]);
        }
    }
    long long INF = totalAbs + 1;
    for (int i = 0; i < V; i++) if (!out[i])
        for (int j = 0; j < V; j++) if (!out[j] && a[i][j]) {
            // i protects j: j in set => i in set: arc j -> i
            dinic.addEdge(j, i, INF);
        }
    long long cut = dinic.maxflow(SRC, SNK);
    cout << (totalPos - cut) << "\n";
    return 0;
}
