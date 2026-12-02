// M1622 Hyper Knight
// Each monster is destroyed from one adjacent cell that must
// already be empty (row 0, or a previously destroyed monster's
// cell): front attack costs a, side a/2, back a/4.  Choosing
// the attacker of every monster so the "cleared before"
// relation reaches every cell from row 0 at minimum total
// cost is a minimum spanning arborescence problem on the grid
// graph rooted at row 0.  Solved with Edmonds' algorithm
// (online cycle contraction, skew heaps with lazy weight
// adjustment, union-find components).  A plain Prim-style
// greedy is NOT optimal here: delaying a cheap frontier
// monster can unlock a much cheaper side/back entry for it.
#include <bits/stdc++.h>
using namespace std;

struct EEdge { int tail, head; long long w; };

struct HeapNode {
    EEdge e;
    long long add = 0;
    int rnk = 1;
    HeapNode *l = nullptr, *r = nullptr;
    explicit HeapNode(const EEdge& e_): e(e_) {}
    void prop() {
        if (add != 0) {
            e.w += add;
            if (l) l->add += add;
            if (r) r->add += add;
            add = 0;
        }
    }
};
int rankOf(HeapNode* x) { return x ? x->rnk : 0; }
HeapNode* mergeHeap(HeapNode* a, HeapNode* b) {
    if (!a) return b;
    if (!b) return a;
    a->prop(); b->prop();
    if (a->e.w > b->e.w) swap(a, b);
    a->r = mergeHeap(a->r, b);
    if (rankOf(a->l) < rankOf(a->r)) swap(a->l, a->r);
    a->rnk = rankOf(a->r) + 1;
    return a;
}

struct DSU {
    vector<int> p, sz;
    DSU(int n = 0): p(n), sz(n, 1) { iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    // union by size; returns new root
    int unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return a;
        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a; sz[a] += sz[b];
        return a;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<vector<long long>> a(N + 1, vector<long long>(M));
    for (int i = 1; i <= N; i++)
        for (int j = 0; j < M; j++) cin >> a[i][j];
    auto id = [&](int i, int j) { return (i - 1) * M + j; };
    int P = N * M;
    int ROOT = P;
    int V = P + 1;
    vector<EEdge> edges;
    edges.reserve(4 * (size_t)P + M);
    for (int i = 1; i <= N; i++) {
        for (int j = 0; j < M; j++) {
            int v = id(i, j);
            long long av = a[i][j];
            // from above (front): neighbour (i-1, j) or row 0
            if (i == 1) edges.push_back({ROOT, v, av});
            else edges.push_back({id(i - 1, j), v, av});
            // from below (back)
            if (i < N) edges.push_back({id(i + 1, j), v, av / 4});
            // from sides
            if (j > 0) edges.push_back({id(i, j - 1), v, av / 2});
            if (j + 1 < M) edges.push_back({id(i, j + 1), v, av / 2});
        }
    }
    DSU dsu(V);
    vector<HeapNode*> heap(V, nullptr);
    for (auto& e : edges) heap[e.head] = mergeHeap(heap[e.head], new HeapNode(e));
    vector<int> seen(V, -1), inTail(V, -1), stackPos(V, -1);
    vector<char> done(V, 0);
    long long res = 0;
    int walkId = 0;
    vector<int> stack;
    for (int s = 0; s < V; s++) {
        if (s == ROOT) continue;
        ++walkId;
        stack.clear();
        int v = s;
        while (true) {
            int C = dsu.find(v);
            int CR = dsu.find(ROOT);
            if (C == CR) break;
            if (done[C]) break;
            if (seen[C] == walkId) {
                // cycle among stack[pos..]: contract them into one component
                int pos = stackPos[C];
                int rep = C;
                for (size_t k = pos; k < stack.size(); k++) {
                    int other = stack[k];
                    if (other == rep) continue;
                    HeapNode* merged = mergeHeap(heap[rep], heap[other]);
                    rep = dsu.unite(rep, other);
                    heap[rep] = merged;
                }
                // the merged component must be reprocessed
                seen[rep] = -1;
                stack.resize(pos);
                v = C; // C is a member node of the merged component
                continue;
            }
            seen[C] = walkId;
            stackPos[C] = (int)stack.size();
            stack.push_back(C);
            // choose minimum incoming edge of C (skipping internal edges)
            HeapNode* h = heap[C];
            EEdge chosen{0, 0, 0};
            while (h) {
                h->prop();
                EEdge e = h->e;
                HeapNode* rest = mergeHeap(h->l, h->r);
                if (dsu.find(e.tail) != C) {
                    chosen = e;
                    h = rest;
                    break;
                }
                h = rest; // discard internal edge
            }
            res += chosen.w;
            if (h) h->add -= chosen.w; // Edmonds weight adjustment
            heap[C] = h;
            inTail[C] = chosen.tail;
            v = chosen.tail;
        }
        for (int C : stack) done[C] = 1;
    }
    cout << res << "\n";
    return 0;
}
