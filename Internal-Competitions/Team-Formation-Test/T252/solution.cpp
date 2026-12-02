#include <bits/stdc++.h>
using namespace std;

// T252 Sage's Shopping Spree.
//
// Characterisation: a set S of items can be collected in one trip iff,
// listing S in increasing size order, every two consecutive items a < b
// satisfy: the minimum edge weight on the tree path between their nodes
// is >= a. (While carrying items up to size a you may only cross edges
// with W >= a; an exchange argument shows increasing pickup order is
// never worse.) So a trip is a chain in the poset a <| b iff a < b and
// pathmin(node[a], node[b]) >= a, and we need a minimum chain cover.
//
// Reverse greedy: process sizes s = N .. 1. Maintain DSU components of
// the subgraph of edges with W >= s (edges are added as s decreases).
// Invariant: each chain built so far (from items > s) has its smallest
// element (its "start") in exactly one component, and only whether a
// component contains a start matters: item s can be prepended to a
// chain iff its component already contains a start (its successor q
// lies in the same component, and prepending s never hurts smaller
// items: any r < s that could be prepended to the old start can be
// prepended to s, since path(r, s) is covered by paths (r, q) and
// (q, s) whose edges are >= r). If the component has no start, s must
// begin a new chain.
int minimum_trips(int N, int K, vector<int> A, vector<int> U, vector<int> V,
                  vector<int> W) {
    vector<int> node_of(N + 1);
    for (int i = 0; i < N; i++) node_of[A[i]] = i;

    vector<vector<pair<int, int>>> by_w(N + 2);
    for (int j = 0; j + 1 < N; j++) by_w[W[j]].push_back({U[j], V[j]});

    vector<int> parent(N);
    iota(parent.begin(), parent.end(), 0);
    vector<char> has_start(N, 0);
    function<int(int)> find = [&](int x) {
        int r = x;
        while (parent[r] != r) r = parent[r];
        while (parent[x] != r) { int nxt = parent[x]; parent[x] = r; x = nxt; }
        return r;
    };

    int trips = 0;
    for (int s = N; s >= 1; s--) {
        for (auto [u, v] : by_w[s]) {
            int ru = find(u), rv = find(v);
            if (ru != rv) {
                parent[ru] = rv;
                has_start[rv] = has_start[rv] | has_start[ru];
            }
        }
        int r = find(node_of[s]);
        if (!has_start[r]) {
            trips++;
            has_start[r] = 1;
        }
    }
    return trips > K ? -1 : trips;
}
