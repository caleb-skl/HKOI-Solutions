// M23C2 Snowy Road (JOI 2016). Anya stores <= 1000 bits per day;
// Boris answers root-path snow sums with <= 20 Ask calls.
//
// Scheme (computed identically by both sides in Init from the tree):
// root the tree at 0. A greedy BFS marks "hub" vertices: the root is
// a hub, and any vertex whose distance to its nearest hub ancestor
// would reach 11 becomes a hub itself. Hence every vertex is within
// 10 edges below its nearest hub ancestor, and there are at most
// (N-1)/11 <= 45 hubs for N <= 500 (each hub owns 11 fresh vertices
// on the path from the previous hub).
//   places 0 .. N-2        : the raw road bits C[i]
//   places 499 + 9j + b    : bit b of the root-path snow sum of the
//                            j-th non-root hub (9 bits, sum <= 499)
// Anya saves the raw bits and each hub's root-path sum. Boris reads
// his city's hub sum (9 Asks, root needs none) and adds the raw bits
// on the <= 10 edges from the hub down to the city: <= 19 Asks.
#include <bits/stdc++.h>
using namespace std;

void Save(int place, int bit);
int Ask(int place);

static const int MAXN = 500;
static const int HUBDIST = 11;
static const int HUBBASE = 499;

static int n_;
static int parent_[MAXN], parentEdge_[MAXN], depth_[MAXN], dh_[MAXN], nearHub_[MAXN];
static bool isHub_[MAXN];
static vector<int> bfsOrder_;
static vector<int> hubs_; // non-root hubs in BFS order

static void InitCommon(int N, vector<int> A, vector<int> B) {
    n_ = N;
    vector<vector<pair<int, int>>> adj(N);
    for (int i = 0; i < N - 1; i++) {
        adj[A[i]].push_back({B[i], i});
        adj[B[i]].push_back({A[i], i});
    }
    bfsOrder_.clear(); hubs_.clear();
    fill(begin(parent_), end(parent_), -1);
    parent_[0] = 0; depth_[0] = 0;
    bfsOrder_.push_back(0);
    for (size_t qi = 0; qi < bfsOrder_.size(); qi++) {
        int v = bfsOrder_[qi];
        for (auto [to, ei] : adj[v]) if (to != parent_[v]) {
            parent_[to] = v; parentEdge_[to] = ei; depth_[to] = depth_[v] + 1;
            bfsOrder_.push_back(to);
        }
    }
    isHub_[0] = true; dh_[0] = 0; nearHub_[0] = 0;
    for (int v : bfsOrder_) {
        if (v != 0) {
            int d = dh_[parent_[v]] + 1;
            if (d == HUBDIST) { isHub_[v] = true; dh_[v] = 0; }
            else { isHub_[v] = false; dh_[v] = d; }
            nearHub_[v] = isHub_[v] ? v : nearHub_[parent_[v]];
        }
        if (v != 0 && isHub_[v]) hubs_.push_back(v);
    }
}

void InitAnya(int N, vector<int> A, vector<int> B) { InitCommon(N, A, B); }

void Anya(vector<int> C) {
    for (int i = 0; i < n_ - 1; i++) Save(i, C[i]);
    static int ps[MAXN];
    ps[0] = 0;
    for (int v : bfsOrder_) if (v != 0) ps[v] = ps[parent_[v]] + C[parentEdge_[v]];
    for (size_t j = 0; j < hubs_.size(); j++) {
        int s = ps[hubs_[j]];
        for (int b = 0; b < 9; b++) Save(HUBBASE + 9 * (int)j + b, (s >> b) & 1);
    }
}

void InitBoris(int N, vector<int> A, vector<int> B) { InitCommon(N, A, B); }

int Boris(int city) {
    int h = nearHub_[city];
    int sum = 0;
    if (h != 0) {
        int j = -1;
        for (size_t t = 0; t < hubs_.size(); t++) if (hubs_[t] == h) { j = (int)t; break; }
        for (int b = 0; b < 9; b++) sum += Ask(HUBBASE + 9 * j + b) << b;
    }
    for (int v = city; v != h; v = parent_[v]) sum += Ask(parentEdge_[v]);
    return sum;
}
