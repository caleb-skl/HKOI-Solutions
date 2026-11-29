#include <bits/stdc++.h>
using namespace std;

// Tree Communication.
// Alice moves once (to a neighbour) and then stays where she is, returning
// -1 on every later call. From then on every distance Bob is shown is the
// true distance to a stationary target, so Bob can hunt by gradient:
// stepping to a neighbour whose distance is smaller is always a step
// towards Alice (on a tree exactly one neighbour qualifies), and a step
// that increases the distance is immediately undone and never repeated.
// Bob first spends a few moves identifying his starting node: he moves to
// a neighbour w1, then tries w1's neighbours one by one until he stands on
// a node whose neighbour set equals his starting set S0. That node is his
// start (or a twin leaf with the same neighbour set, which is
// observationally identical: same adjacency, same distances to Alice).
// After that a depth-first walk with distance pruning reaches Alice in at
// most dist + 2 * (probed side branches) <= 3N moves, inside the 4N limit.
// The strategy ignores D, so it serves both versions of the task (D the
// diameter on a general tree; D the initial distance on a binary tree).

int alice(int D, set<int> Adj, int p) {
    static bool moved = false;
    if (p == -1) moved = false; // a fresh game starts with p == -1
    if (!moved && !Adj.empty()) {
        moved = true;
        return *Adj.begin();
    }
    return -1;
}

namespace bobstate {
    struct Frame {
        int node;
        int parent;
        vector<int> nbrs;
        size_t idx = 0;
        int dist = 0;
    };
    static int stage = 0;          // 0 fresh, 1 at w1, 2 at candidate, 3 back at w1, 4 in DFS
    static set<int> S0;            // neighbour set of Bob's start node
    static int w1 = -1;            // first neighbour Bob moved to
    static vector<int> cand;       // candidates for the start node's label
    static size_t candIdx = 0;
    static vector<Frame> st;       // DFS stack
    static int pending = 0;        // 1 = last move was a probe, 2 = last move was a return
    static int lastProbe = -1;     // label returned by the last probe move
    static int chooseMove() {
        Frame& f = st.back();
        while (f.idx < f.nbrs.size() && f.nbrs[f.idx] == f.parent) f.idx++;
        if (f.idx < f.nbrs.size()) {
            int nb = f.nbrs[f.idx++];
            pending = 1;
            lastProbe = nb;
            return nb;
        }
        st.pop_back();
        if (st.empty()) return -1;
        pending = 2;
        return st.back().node;
    }
}

int bob(int D, set<int> Adj, int p) {
    using namespace bobstate;
    if (p == 0) return -1; // already together (the grader stops before this)
    switch (stage) {
        case 0: {
            S0 = Adj;
            w1 = *Adj.begin();
            stage = 1;
            return w1;
        }
        case 1: {
            cand.assign(Adj.begin(), Adj.end());
            candIdx = 0;
            stage = 2;
            return cand[candIdx];
        }
        case 2: {
            if (Adj == S0) {
                // Start node identified: begin the DFS here.
                st.clear();
                Frame f;
                f.node = cand[candIdx];
                f.parent = -1;
                f.nbrs.assign(Adj.begin(), Adj.end());
                f.dist = p;
                st.push_back(std::move(f));
                stage = 4;
                return chooseMove();
            }
            stage = 3;
            return w1;
        }
        case 3: {
            candIdx++;
            if (candIdx >= cand.size()) { stage = 4; return -1; } // cannot happen
            stage = 2;
            return cand[candIdx];
        }
        default: { // stage 4
            if (pending == 1) {
                Frame& f = st.back();
                if (p < f.dist) {
                    // The probe stepped towards Alice: enter the new node.
                    Frame nf;
                    nf.node = lastProbe;
                    nf.parent = f.node;
                    nf.nbrs.assign(Adj.begin(), Adj.end());
                    nf.dist = p;
                    st.push_back(std::move(nf));
                    return chooseMove();
                }
                // Away step: go straight back to the probing node.
                pending = 2;
                return f.node;
            }
            // pending == 2: back at st.back().node; continue its scan.
            return chooseMove();
        }
    }
}

#ifdef LOCAL_TEST
// Mock grader: first line "N startA startB", then N-1 edges.
// argv[1] = "late" makes Bob's first p a real distance instead of -1.
#include <queue>
static vector<vector<int>> g;
static int distBFS(int a, int b) {
    vector<int> d(g.size(), -1);
    queue<int> q;
    d[a] = 0; q.push(a);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        if (u == b) return d[u];
        for (int v : g[u]) if (d[v] == -1) { d[v] = d[u] + 1; q.push(v); }
    }
    return -1;
}
int main(int argc, char** argv) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    bool lateP = argc > 1 && string(argv[1]) == "late";
    int N, sA, sB;
    if (!(cin >> N >> sA >> sB)) return 0;
    g.assign(N + 1, {});
    vector<pair<int,int>> edges;
    for (int i = 0; i < N - 1; i++) {
        int u, v; cin >> u >> v;
        g[u].push_back(v); g[v].push_back(u);
        edges.push_back({u, v});
    }
    int D = 0;
    for (int i = 1; i <= N; i++)
        for (int j = 1; j <= N; j++)
            D = max(D, distBFS(i, j));
    int posA = sA, posB = sB;
    long long moves = 0;
    bool allMoving = true;
    bool bobMoved = false;
    for (int round = 0; round < 100000; round++) {
        // Alice's turn
        {
            set<int> adj(g[posA].begin(), g[posA].end());
            int p = bobMoved ? distBFS(posA, posB) : -1;
            int r = alice(D, adj, p);
            if (r == -1) {
                allMoving = false;
            } else {
                if (adj.find(r) == adj.end()) { cout << "Wrong Answer: alice illegal move\n"; return 0; }
                posA = r; moves++;
                if (posA == posB) {
                    cout << "Accepted: Number of moves: " << moves << (allMoving ? ", all rounds moving." : ", but some rounds not moving.") << "\n";
                    return 0;
                }
            }
        }
        // Bob's turn
        {
            set<int> adj(g[posB].begin(), g[posB].end());
            int p = (round == 0 && !lateP) ? -1 : distBFS(posB, posA);
            int r = bob(D, adj, p);
            if (r == -1) {
                allMoving = false;
            } else {
                if (adj.find(r) == adj.end()) { cout << "Wrong Answer: bob illegal move\n"; return 0; }
                posB = r; moves++; bobMoved = true;
                if (posA == posB) {
                    cout << "Accepted: Number of moves: " << moves << (allMoving ? ", all rounds moving." : ", but some rounds not moving.") << "\n";
                    return 0;
                }
            }
        }
        if (moves > 4LL * N) { cout << "Wrong Answer: too many moves\n"; return 0; }
    }
    cout << "Wrong Answer: never met\n";
    return 0;
}
#endif
