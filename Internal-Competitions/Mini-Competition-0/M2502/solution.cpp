// M2502 Twin Dance (current variant)
// The recorded dances are the swaps performed by Bubble
// Sort or by Selection Sort (the swap-immediately variant)
// on some unknown arrangement of distinct heights.  Both
// algorithms compare FIXED position pairs in a fixed order;
// the dancers currently at those positions are determined
// by the swaps so far.  Walk the comparison list: if the
// next recorded dance equals this comparison, it is a swap
// (left item taller); otherwise it is a non-swap (left item
// shorter).  Feasibility = the resulting strict inequalities
// between dancers are acyclic.  Decide bubble / selection /
// uncertain by which algorithms are feasible.
#include <bits/stdc++.h>
using namespace std;

// comparisons: list of position pairs (l, r), 0-based, l < r
bool feasible(int N, const vector<pair<int, int>>& comps,
              const vector<pair<int, int>>& dances) {
    vector<int> at(N);
    iota(at.begin(), at.end(), 0); // position -> dancer
    vector<vector<int>> adj(N);
    vector<int> indeg(N, 0);
    vector<pair<int, int>> edges;
    size_t p = 0;
    for (auto [l, r] : comps) {
        int dl = at[l], dr = at[r];
        bool isSwap = (p < dances.size() && dances[p].first == l && dances[p].second == r);
        if (isSwap) {
            p++;
            // dl taller than dr: edge dr -> dl (dr before dl in ascending order)
            edges.push_back({dr, dl});
            swap(at[l], at[r]);
        } else {
            // dl shorter than dr
            edges.push_back({dl, dr});
        }
    }
    if (p != dances.size()) return false;
    for (auto& e : edges) {
        adj[e.first].push_back(e.second);
        indeg[e.second]++;
    }
    // Kahn
    queue<int> q;
    for (int i = 0; i < N; i++) if (!indeg[i]) q.push(i);
    int seen = 0;
    while (!q.empty()) {
        int u = q.front(); q.pop(); seen++;
        for (int v : adj[u]) if (--indeg[v] == 0) q.push(v);
    }
    return seen == N;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<pair<int, int>> dances(M);
    for (auto& d : dances) {
        cin >> d.first >> d.second;
        --d.first; --d.second;
    }
    vector<pair<int, int>> bubbleComps, selComps;
    for (int i = 0; i < N - 1; i++)
        for (int j = 0; j < N - 1 - i; j++)
            bubbleComps.push_back({j, j + 1});
    for (int i = 0; i < N - 1; i++)
        for (int j = i + 1; j < N; j++)
            selComps.push_back({i, j});
    bool b = feasible(N, bubbleComps, dances);
    bool s = feasible(N, selComps, dances);
    if (b && s) cout << "uncertain\n";
    else if (b) cout << "bubble\n";
    else if (s) cout << "selection\n";
    else cout << "uncertain\n"; // cannot happen per the guarantee
    return 0;
}
