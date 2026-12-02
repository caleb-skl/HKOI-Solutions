// M24A1 Balance (CEOI 2023).
// Reorder each core's S submissions (S a power of two) so that
// for every task, its counts in the S minutes differ by at
// most one.
//
// Method: equitable edge colouring of the bipartite multigraph
// cores x tasks by recursive halving. One halving step splits
// a set of submissions into two groups so that every core and
// every task has floor(d/2) or ceil(d/2) of its d submissions
// in each group: make all degrees even with dummy edges
// (odd-degree cores are paired with a dummy task, odd-degree
// tasks with a dummy core, plus one dummy-dummy edge when the
// counts are odd), take an Euler circuit of each component of
// the augmented bipartite graph, orient it consistently, and
// let one group be the edges oriented from the core side to
// the task side. Along an Euler circuit the edges at every
// vertex alternate in/out, so each vertex keeps floor or ceil
// of half its (augmented) degree in each group. Recursing
// log2(S) times gives each core every minute exactly once and
// each task balanced per-minute counts.
#include <bits/stdc++.h>
using namespace std;

int N, S, T;
vector<int> subCore, subTask;   // per submission
vector<int> answer;             // minute per submission
vector<int> edgeGroup;          // scratch: group of an edge in current halve()
int groupStamp = 0;             // timestamp for edgeGroup validity
vector<int> edgeSeen;           // stamp array parallel to edgeGroup

// Split `edges` into two halves with the degree property;
// returns the first half (edges oriented core -> task).
vector<int> halve(const vector<int>& edges) {
    int V = N + T + 2;
    int DT = N + T, DC = N + T + 1;
    vector<vector<pair<int,int>>> adj(V);   // (to, edge id); dummy ids < 0
    vector<int> deg(V, 0);
    auto addEdge = [&](int u, int v, int id) {
        adj[u].push_back({v, id});
        adj[v].push_back({u, id});
        deg[u]++; deg[v]++;
    };
    for (int e : edges) addEdge(subCore[e], N + subTask[e], e);
    vector<int> oddL, oddR;
    for (int i = 0; i < N; i++) if (deg[i] % 2) oddL.push_back(i);
    for (int j = 0; j < T; j++) if (deg[N + j] % 2) oddR.push_back(N + j);
    int nd = 0;
    for (int u : oddL) addEdge(u, DT, -(++nd));
    for (int v : oddR) addEdge(DC, v, -(++nd));
    if (oddL.size() % 2) addEdge(DC, DT, -(++nd));

    vector<char> usedReal(subCore.size(), 0);
    vector<char> usedDummy(nd + 1, 0);
    auto isUsed = [&](int id) { return id >= 0 ? (bool)usedReal[id] : (bool)usedDummy[-id]; };
    auto setUsed = [&](int id) { if (id >= 0) usedReal[id] = 1; else usedDummy[-id] = 1; };
    vector<size_t> ptr(V, 0);
    ++groupStamp;
    // Stack-based Hierholzer per component; record each real
    // edge's traversal direction.
    struct Frame { int v, ein, from; };
    vector<Frame> st;
    vector<tuple<int,int,int>> circ;    // (edge id, from, to)
    for (int start = 0; start < V; start++) {
        while (true) {
            while (ptr[start] < adj[start].size() && isUsed(adj[start][ptr[start]].second)) ptr[start]++;
            if (ptr[start] >= adj[start].size()) break;
            st.clear(); circ.clear();
            st.push_back({start, INT_MIN, -1});
            while (!st.empty()) {
                Frame fr = st.back();
                int v = fr.v;
                while (ptr[v] < adj[v].size() && isUsed(adj[v][ptr[v]].second)) ptr[v]++;
                if (ptr[v] >= adj[v].size()) {
                    st.pop_back();
                    if (fr.ein != INT_MIN) circ.push_back({fr.ein, fr.from, v});
                } else {
                    auto [to, eid] = adj[v][ptr[v]++];
                    setUsed(eid);
                    st.push_back({to, eid, v});
                }
            }
            for (auto& [eid, from, to] : circ) {
                if (eid < 0) continue;
                bool fromCoreSide = from < N || from == DC;
                edgeGroup[eid] = fromCoreSide ? 1 : 0;
                edgeSeen[eid] = groupStamp;
            }
        }
    }
    vector<int> first;
    for (int e : edges)
        if (edgeSeen[e] == groupStamp && edgeGroup[e] == 1) first.push_back(e);
    return first;
}

void solveRec(vector<int> edges, int minuteBase, int size) {
    if (edges.empty()) return;
    if (size == 1) {
        for (int e : edges) answer[e] = minuteBase;
        return;
    }
    vector<int> a = halve(edges);
    vector<char> inA(subCore.size(), 0);
    for (int e : a) inA[e] = 1;
    vector<int> b;
    b.reserve(edges.size() - a.size());
    for (int e : edges) if (!inA[e]) b.push_back(e);
    solveRec(move(a), minuteBase, size / 2);
    solveRec(move(b), minuteBase + size / 2, size / 2);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!(cin >> N >> S >> T)) return 0;
    int E = N * S;
    subCore.resize(E); subTask.resize(E); answer.resize(E);
    edgeGroup.assign(E, 0); edgeSeen.assign(E, 0);
    vector<vector<int>> grid(N, vector<int>(S));
    for (int i = 0; i < N; i++)
        for (int j = 0; j < S; j++) {
            int t; cin >> t; --t;
            grid[i][j] = t;
            int e = i * S + j;
            subCore[e] = i; subTask[e] = t;
        }
    vector<int> all(E);
    iota(all.begin(), all.end(), 0);
    solveRec(move(all), 0, S);
    vector<vector<int>> out(N, vector<int>(S, 0));
    for (int i = 0; i < N; i++)
        for (int j = 0; j < S; j++) {
            int e = i * S + j;
            out[i][answer[e]] = grid[i][j] + 1;
        }
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < S; j++) {
            if (j) cout << ' ';
            cout << out[i][j];
        }
        cout << '\n';
    }
    return 0;
}
