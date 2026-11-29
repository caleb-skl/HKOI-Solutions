#include <bits/stdc++.h>
using namespace std;

// M2542 Rainbow Cards (file I/O: rainbow.in / rainbow.out; stdin/stdout
// are used when rainbow.in is absent).
//
// Card i offers two (colour, value) options. For each prefix, choose
// one option per card with all colours distinct, maximising the total
// value, or report -1. Colours are vertices and cards are edges of a
// graph: an assignment exists iff every component has at most as many
// edges as vertices (pseudoforest), and once a component violates
// this every later prefix is impossible too. On a tree component the
// optimum is a two-state DP (vertex free / vertex already used by the
// edge to its parent; at most one child edge may take a free vertex).
// A loop card forces its colour (best of its two values); a unicyclic
// component is solved by trying both endpoints of one cycle edge.
// Components are maintained with DSU + small-to-large member/edge
// lists and the affected component's DP is recomputed on each change:
// O(component size) per card, O(N^2) worst case - a reference
// implementation.

struct DSU {
    vector<int> p, s;
    DSU(int n = 0) { init(n); }
    void init(int n) { p.resize(n); s.assign(n, 1); iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
};

struct EdgeInfo {
    int u, v;          // colour vertices (u == v for a loop card)
    long long vu, vv;  // value of the card's side at u / at v
};

int N;
vector<EdgeInfo> cards;

// component data, keyed by DSU root
struct Comp {
    vector<int> verts;
    vector<int> edges; // indices into cards
    long long answer = 0;
    bool bad = false;
};

// DP on a tree (adjacency: vertex -> list of (neighbour, edge idx))
long long down_dp(int root, bool root_taken, const vector<vector<pair<int,int>>> &adj, int SZ) {
    // iterative post-order; returns max total for the tree when the
    // root is (not) available to its incident edges. -4e18 if impossible.
    vector<int> parent(SZ, -2);
    vector<int> order;
    order.reserve(adj.size());
    // build local index mapping via stack over the component only
    vector<int> st;
    st.push_back(root);
    parent[root] = -1;
    while (!st.empty()) {
        int x = st.back(); st.pop_back();
        order.push_back(x);
        for (auto [w, ei] : adj[x]) if (w != parent[x]) { parent[w] = x; st.push_back(w); }
    }
    vector<long long> F(SZ, 0), G(SZ, 0);
    for (int oi = (int)order.size() - 1; oi >= 0; oi--) {
        int x = order[oi];
        long long sumG = 0;
        long long bestGain = LLONG_MIN / 4;
        for (auto [w, ei] : adj[x]) if (w != parent[x]) {
            const EdgeInfo &e = cards[ei];
            long long valAtW = (e.u == w) ? e.vu : e.vv;
            long long valAtX = (e.u == x) ? e.vu : e.vv;
            long long toChild = valAtW + G[w];
            long long toX = valAtX + F[w];
            sumG += toChild;
            bestGain = max(bestGain, toX - toChild);
        }
        G[x] = sumG;
        F[x] = sumG + max(0LL, bestGain == LLONG_MIN / 4 ? 0LL : bestGain);
    }
    return root_taken ? G[root] : F[root];
}

long long solve_component(const Comp &comp, const vector<vector<pair<int,int>>> &adjAll, int maxColour) {
    int V = (int)comp.verts.size();
    int E = (int)comp.edges.size();
    if (E > V) return LLONG_MIN; // infeasible
    // find loop edge if any
    int loopEdge = -1;
    for (int ei : comp.edges) if (cards[ei].u == cards[ei].v) loopEdge = ei;
    // build component adjacency (excluding loop edge)
    vector<vector<pair<int,int>>> adj(maxColour + 1);
    vector<int> deg(maxColour + 1, 0);
    for (int ei : comp.edges) {
        if (ei == loopEdge) continue;
        int u = cards[ei].u, v = cards[ei].v;
        adj[u].push_back({v, ei});
        adj[v].push_back({u, ei});
        deg[u]++; deg[v]++;
    }
    if (loopEdge >= 0) {
        int lv = cards[loopEdge].u;
        long long loopVal = max(cards[loopEdge].vu, cards[loopEdge].vv);
        return loopVal + down_dp(lv, true, adj, maxColour + 1);
    }
    if (E == V) {
        // unicyclic: find a cycle edge by leaf peeling
        vector<int> d = deg;
        queue<int> qq;
        vector<char> removed(maxColour + 1, 0);
        for (int x : comp.verts) if (d[x] <= 1) qq.push(x);
        while (!qq.empty()) {
            int x = qq.front(); qq.pop();
            removed[x] = 1;
            for (auto [w, ei] : adj[x]) if (!removed[w]) {
                if (--d[w] == 1) qq.push(w);
            }
        }
        int cycleEdge = -1;
        for (int ei : comp.edges) {
            int u = cards[ei].u, v = cards[ei].v;
            if (!removed[u] && !removed[v]) { cycleEdge = ei; break; }
        }
        int a = cards[cycleEdge].u, b = cards[cycleEdge].v;
        // case 1: cycle edge assigned to a; case 2: to b.
        vector<vector<pair<int,int>>> adj2(maxColour + 1);
        for (int ei : comp.edges) {
            if (ei == cycleEdge) continue;
            int u = cards[ei].u, v = cards[ei].v;
            adj2[u].push_back({v, ei});
            adj2[v].push_back({u, ei});
        }
        long long caseA = cards[cycleEdge].vu + down_dp(a, true, adj2, maxColour + 1);
        long long caseB = cards[cycleEdge].vv + down_dp(b, true, adj2, maxColour + 1);
        return max(caseA, caseB);
    }
    // tree
    return down_dp(comp.verts[0], false, adj, maxColour + 1);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ifstream fin("rainbow.in");
    istream &in = fin ? fin : cin;
    ofstream fout;
    if (fin) fout.open("rainbow.out");
    ostream &out = fin ? fout : cout;
    if (!(in >> N)) return 0;
    cards.resize(N);
    int maxColour = 0;
    for (int i = 0; i < N; i++) {
        long long A, X, B, Y;
        in >> A >> X >> B >> Y;
        cards[i] = {(int)A, (int)B, X, Y};
        maxColour = max({maxColour, (int)A, (int)B});
    }
    DSU dsu(maxColour + 1);
    vector<Comp> comps(maxColour + 1);
    for (int c = 0; c <= maxColour; c++) comps[c].verts = {c};
    vector<vector<pair<int,int>>> adjUnused;
    long long total = 0;
    bool dead = false;
    vector<long long> answers;
    answers.reserve(N);
    for (int i = 0; i < N; i++) {
        if (dead) { answers.push_back(-1); continue; }
        int u = cards[i].u, v = cards[i].v;
        int ru = dsu.find(u), rv = dsu.find(v);
        if (ru != rv) {
            total -= comps[ru].answer + comps[rv].answer;
            // union by size
            if (comps[ru].verts.size() < comps[rv].verts.size()) swap(ru, rv);
            comps[ru].verts.insert(comps[ru].verts.end(), comps[rv].verts.begin(), comps[rv].verts.end());
            comps[ru].edges.insert(comps[ru].edges.end(), comps[rv].edges.begin(), comps[rv].edges.end());
            comps[ru].edges.push_back(i);
            dsu.p[rv] = ru;
            long long a = solve_component(comps[ru], adjUnused, maxColour);
            if (a == LLONG_MIN) { dead = true; answers.push_back(-1); continue; }
            comps[ru].answer = a;
            total += a;
        } else {
            total -= comps[ru].answer;
            comps[ru].edges.push_back(i);
            long long a = solve_component(comps[ru], adjUnused, maxColour);
            if (a == LLONG_MIN) { dead = true; answers.push_back(-1); continue; }
            comps[ru].answer = a;
            total += a;
        }
        answers.push_back(total);
    }
    for (long long a : answers) out << a << "\n";
    return 0;
}
