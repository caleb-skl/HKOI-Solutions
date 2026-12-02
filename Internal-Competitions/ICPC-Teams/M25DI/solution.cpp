// M25DI Triangular Subnetting
// Triangular array of nodes (r, c), 1 <= c <= r <= N; neighbours are
// (r, c+-1), (r-1, c-1), (r-1, c), (r+1, c), (r+1, c+1). Partition
// all but at most one node into groups of K+1: one master plus K of
// its neighbours.
//
//  - Counting: a scheme needs V = N(N+1)/2 == 0 or 1 (mod K+1).
//  - K = 1: a Hamiltonian path exists (odd rows left-to-right, even
//    rows right-to-left, dropping at the ends); pair consecutive
//    nodes along it.
//  - K >= 7: impossible -- no node has 7 neighbours (max degree 6),
//    and V >= 3 forces at least one group.
//  - K = 2: induction on N in strips of 3 rows. The bottom strip
//    (rows N-2..N) has 3N-3 == 0 (mod 3) nodes and is tiled by a
//    column-sweep DP whose state is the occupancy of two columns
//    (stars reach at most one column sideways); the top N-3 rows
//    are the same problem recursively, with base cases N <= 5 done
//    by exact-cover search.
//  - 3 <= K <= 6: exact-cover backtracking search (used for the
//    small instances; the search is capped, see README).
#include <bits/stdc++.h>
using namespace std;

static int N, K;
struct Group { vector<pair<int,int>> nodes; };  // nodes[0] = master
static vector<Group> answer;

static vector<pair<int,int>> neighbours(int r, int c, int n) {
    vector<pair<int,int>> v;
    const int dr[6] = {0, 0, -1, -1, 1, 1};
    const int dc[6] = {-1, 1, -1, 0, 0, 1};
    for (int k = 0; k < 6; k++) {
        int rr = r + dr[k], cc = c + dc[k];
        if (rr >= 1 && rr <= n && cc >= 1 && cc <= rr) v.push_back({rr, cc});
    }
    return v;
}

// ---------- generic exact-cover search (small node counts) ----------
// Nodes are (r, c) with 1 <= c <= r <= n, plus optionally an extra
// rectangular strip region handled by the caller through node lists.
struct Search {
    int V, K, leftover;             // leftover: 0/1 still available
    vector<vector<int>> adj;
    vector<char> used;
    vector<Group> *out;
    vector<pair<int,int>> coord;     // id -> (r, c)
    long long budget;
    bool dfs() {
        if (--budget < 0) return false;
        int v = -1;
        for (int i = 0; i < V; i++) if (!used[i]) { v = i; break; }
        if (v == -1) return true;
        // count remaining
        int rem = 0;
        for (int i = 0; i < V; i++) if (!used[i]) rem++;
        if (rem == leftover) return true;      // only the spare node(s) left
        // option 1: v is the leftover node
        if (leftover > 0) {
            used[v] = 2; leftover--;
            if (dfs()) return true;
            used[v] = 0; leftover++;
        }
        // option 2: v is a master; choose K unused neighbours
        {
            vector<int> cand;
            for (int u : adj[v]) if (!used[u]) cand.push_back(u);
            if ((int)cand.size() >= K) {
                vector<int> pick;
                function<bool(int)> go = [&](int start) -> bool {
                    if ((int)pick.size() == K) {
                        used[v] = 1;
                        for (int u : pick) used[u] = 1;
                        Group gr; gr.nodes.push_back(coord[v]);
                        for (int u : pick) gr.nodes.push_back(coord[u]);
                        out->push_back(gr);
                        if (dfs()) return true;
                        out->pop_back();
                        used[v] = 0;
                        for (int u : pick) used[u] = 0;
                        return false;
                    }
                    for (int i = start; i < (int)cand.size(); i++) {
                        pick.push_back(cand[i]);
                        if (go(i + 1)) return true;
                        pick.pop_back();
                    }
                    return false;
                };
                if (go(0)) return true;
            }
        }
        // option 3: v is a child of an unused neighbour u (the master)
        for (int u : adj[v]) {
            if (used[u]) continue;
            vector<int> cand;
            for (int w : adj[u]) if (w != v && !used[w]) cand.push_back(w);
            if ((int)cand.size() < K - 1) continue;
            vector<int> pick;
            function<bool(int)> go = [&](int start) -> bool {
                if ((int)pick.size() == K - 1) {
                    used[u] = 1; used[v] = 1;
                    for (int w : pick) used[w] = 1;
                    Group gr; gr.nodes.push_back(coord[u]);
                    gr.nodes.push_back(coord[v]);
                    for (int w : pick) gr.nodes.push_back(coord[w]);
                    out->push_back(gr);
                    if (dfs()) return true;
                    out->pop_back();
                    used[u] = 0; used[v] = 0;
                    for (int w : pick) used[w] = 0;
                    return false;
                }
                for (int i = start; i < (int)cand.size(); i++) {
                    pick.push_back(cand[i]);
                    if (go(i + 1)) return true;
                    pick.pop_back();
                }
                return false;
            };
            if (go(0)) return true;
        }
        return false;
    }
};

static bool searchTriangle(int n, int kk, int leftover, vector<Group> &out) {
    Search s;
    s.K = kk; s.leftover = leftover; s.out = &out;
    s.budget = 20000000;
    map<pair<int,int>, int> id;
    for (int r = 1; r <= n; r++)
        for (int c = 1; c <= r; c++) {
            id[{r, c}] = (int)s.coord.size();
            s.coord.push_back({r, c});
        }
    s.V = (int)s.coord.size();
    s.adj.assign(s.V, {});
    for (int i = 0; i < s.V; i++) {
        auto [r, c] = s.coord[i];
        for (auto nb : neighbours(r, c, n)) s.adj[i].push_back(id[nb]);
    }
    s.used.assign(s.V, 0);
    return s.dfs();
}

// ---------- K = 2 strip sweep ----------
// Tile rows base..base+2 (base = n-2) of the big triangle, columns
// 1..n. Local row lr in {0,1,2} is global row base+lr; node exists
// iff c <= base+lr. Stars use only strip nodes.
struct Strip {
    int base, n;
    vector<Group> *out;
    unordered_map<long long, char> dead;
    // occupancy masks: bit lr of a column mask = covered (or absent)
    int baseMask(int col) const {
        int mk = 0;
        for (int lr = 0; lr < 3; lr++)
            if (col < 1 || col > base + lr) mk |= (1 << lr);
        return mk;
    }
    bool exists(int lr, int col) const {
        return col >= 1 && col <= base + lr;
    }
    // neighbours of (lr, col) within the strip, as (lr, col) pairs
    vector<pair<int,int>> nbrs(int lr, int col) const {
        vector<pair<int,int>> v;
        const int dr[6] = {0, 0, -1, -1, 1, 1};
        const int dc[6] = {-1, 1, -1, 0, 0, 1};
        for (int k = 0; k < 6; k++) {
            int rr = lr + dr[k], cc = col + dc[k];
            if (rr >= 0 && rr < 3 && exists(rr, cc)) v.push_back({rr, cc});
        }
        return v;
    }
    // masks: A (col j), B (col j+1), C (col j+2 partial placements)
    bool place(int j, int A, int B, int C, vector<array<int,4>> &chosen) {
        // find first uncovered node of column j
        int target = -1;
        for (int lr = 0; lr < 3; lr++)
            if (!(A & (1 << lr))) { target = lr; break; }
        if (target == -1) {
            // column j complete: shift
            return solve(j + 1, B, C, chosen);
        }
        // candidate stars covering (target, j), centre in column j or j+1
        for (int clr = 0; clr < 3; clr++) {
            for (int ccol = j; ccol <= j + 1; ccol++) {
                // centre (clr, ccol) must be an existing uncovered node
                int cmask = (ccol == j ? A : B);
                if (!exists(clr, ccol)) continue;
                if (cmask & (1 << clr)) continue;
                // the star must cover (target, j)
                bool centreIsTarget = (clr == target && ccol == j);
                auto nb = nbrs(clr, ccol);
                bool coversTarget = centreIsTarget;
                for (auto [r2, c2] : nb) if (r2 == target && c2 == j) coversTarget = true;
                if (!coversTarget) continue;
                // choose 2 children among uncovered neighbours with col >= j
                vector<pair<int,int>> cand;
                for (auto [r2, c2] : nb) {
                    if (c2 < j) continue;
                    int mk = (c2 == j ? A : (c2 == j + 1 ? B : C));
                    if (mk & (1 << r2)) continue;
                    cand.push_back({r2, c2});
                }
                int sz = (int)cand.size();
                for (int a = 0; a < sz; a++) {
                    for (int b = a + 1; b < sz; b++) {
                        auto ch1 = cand[a], ch2 = cand[b];
                        if (!centreIsTarget) {
                            bool hasT = (ch1.first == target && ch1.second == j) ||
                                        (ch2.first == target && ch2.second == j);
                            if (!hasT) continue;
                        }
                        int A2 = A, B2 = B, C2 = C;
                        auto mark = [&](int lr, int col) {
                            if (col == j) A2 |= (1 << lr);
                            else if (col == j + 1) B2 |= (1 << lr);
                            else C2 |= (1 << lr);
                        };
                        mark(clr, ccol); mark(ch1.first, ch1.second); mark(ch2.first, ch2.second);
                        chosen.push_back({clr, ccol, 0, 0});
                        chosen.push_back({ch1.first, ch1.second, 0, 0});
                        chosen.push_back({ch2.first, ch2.second, 0, 0});
                        if (place(j, A2, B2, C2, chosen)) return true;
                        chosen.pop_back(); chosen.pop_back(); chosen.pop_back();
                    }
                }
            }
        }
        return false;
    }
    bool solve(int j, int A, int B, vector<array<int,4>> &chosen) {
        if (j > n + 1) return A == 7;
        if (j == n + 1) return A == 7;
        long long key = ((long long)j << 6) | (A << 3) | B;
        if (dead.count(key)) return false;
        int C = baseMask(j + 2);
        size_t before = chosen.size();
        if (place(j, A, B, C, chosen)) return true;
        chosen.resize(before);
        dead[key] = 1;
        return false;
    }
    bool run() {
        vector<array<int,4>> chosen;
        if (!solve(1, baseMask(1), baseMask(2), chosen)) return false;
        // chosen is a flat list of triples (centre, child, child)*
        for (size_t i = 0; i + 3 <= chosen.size(); i += 3) {
            Group gr;
            for (int t = 0; t < 3; t++) {
                int lr = chosen[i + t][0], col = chosen[i + t][1];
                gr.nodes.push_back({base + lr, col});
            }
            out->push_back(gr);
        }
        return true;
    }
};

static bool buildK2(int n) {
    if (n <= 5) {
        long long V = 1LL * n * (n + 1) / 2;
        int leftover = (int)(V % 3);
        return searchTriangle(n, 2, leftover, answer);
    }
    Strip st;
    st.base = n - 2; st.n = n; st.out = &answer;
    if (!st.run()) return false;
    return buildK2(n - 3);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!(cin >> N >> K)) return 0;
    long long V = 1LL * N * (N + 1) / 2;
    long long rem = V % (K + 1);
    if (rem != 0 && rem != 1) { cout << -1 << "\n"; return 0; }
    if (V <= 1) { cout << 0 << "\n"; return 0; }
    bool ok = false;
    if (K == 1) {
        // Hamiltonian path: odd rows L->R, even rows R->L.
        vector<pair<int,int>> path;
        for (int r = 1; r <= N; r++) {
            if (r % 2 == 1) for (int c = 1; c <= r; c++) path.push_back({r, c});
            else for (int c = r; c >= 1; c--) path.push_back({r, c});
        }
        for (size_t i = 0; i + 1 < path.size(); i += 2) {
            Group gr; gr.nodes = {path[i], path[i + 1]};
            answer.push_back(gr);
        }
        ok = true;
    } else if (K >= 7) {
        ok = false;
    } else if (K == 2) {
        ok = buildK2(N);
    } else {
        // 3 <= K <= 6: exact-cover search (small instances)
        if (V <= 70) ok = searchTriangle(N, K, (int)rem, answer);
        else ok = false;
    }
    if (!ok) { cout << -1 << "\n"; return 0; }
    cout << answer.size() << "\n";
    for (auto &gr : answer) {
        for (size_t i = 0; i < gr.nodes.size(); i++) {
            if (i) cout << ' ';
            cout << gr.nodes[i].first << ' ' << gr.nodes[i].second;
        }
        cout << "\n";
    }
    return 0;
}
