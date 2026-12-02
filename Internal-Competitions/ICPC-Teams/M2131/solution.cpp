// M2131 Bicycle Lanes
//
// Streets are all grid lines. Walking costs W per unit anywhere; cycling
// costs 1 per unit but only on lane streets: vertical lines x = kV and
// horizontal lines y = kH. Find the minimum time from (xi, yi) to (xj, yj).
//
// The optimum is found by Dijkstra over a constant-size candidate graph.
// Its vertices are the start S, the target T, the two rectangle corners
// (xi, yj) and (xj, yi), the points where a vertical lane bracketing xi or
// xj meets the start's or target's row, the points where a horizontal lane
// bracketing yi or yj meets the start's or target's column, and all
// intersections of those lanes. Between every pair of vertices there is a
// walk edge of cost W * Manhattan distance; between two vertices on a
// common lane line there is also a ride edge of cost = distance.
//
// Why this suffices: in an optimal route, every maximal walk can be slid
// until it starts/ends at the start's or target's row/column or on a lane
// (all cost functions are piecewise linear in the sliding coordinate with
// breakpoints only there), and riding on a lane farther away than the
// bracketing lanes of xi/xj (resp. yi/yj) is never better than riding the
// bracketing one, since a ride costs the same per unit on every lane while
// the walks to reach it only get longer. Crossing between two vertical
// lanes uses a horizontal lane nearest the travelled height interval,
// which is always one of the bracketing lanes of yi or yj (or one lying
// between them, which a bracketing endpoint reproduces at the same cost).
// The corner vertices matter: riding a lane at the start's height all the
// way to the target's column and then walking can beat any route that
// leaves the lane at a bracketing lane of xj.
//
// All arithmetic is int64 with caps: a walk edge is at most
// 10^9 * 2*10^9 = 2e18, well inside int64.

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll LIM = (ll)4000000000000000000LL; // 4e18 cap, sums stay < 9.22e18

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll V, H, W;
    if (!(cin >> V >> H >> W)) return 0;
    ll xi, yi, xj, yj;
    cin >> xi >> yi;
    cin >> xj >> yj;

    // Lanes bracketing the start/target coordinates.
    vector<ll> Aset, Bset; // vertical lane x's, horizontal lane y's
    for (ll c : {xi, xj}) {
        ll lo = (c / V) * V;
        Aset.push_back(lo);
        Aset.push_back(lo + V);
    }
    for (ll c : {yi, yj}) {
        ll lo = (c / H) * H;
        Bset.push_back(lo);
        Bset.push_back(lo + H);
    }
    sort(Aset.begin(), Aset.end());
    Aset.erase(unique(Aset.begin(), Aset.end()), Aset.end());
    sort(Bset.begin(), Bset.end());
    Bset.erase(unique(Bset.begin(), Bset.end()), Bset.end());

    // Candidate vertices; index 0 = S, index 1 = T.
    vector<pair<ll, ll>> nodes;
    map<pair<ll, ll>, int> idx;
    auto addNode = [&](ll x, ll y) {
        pair<ll, ll> p{x, y};
        if (!idx.count(p)) {
            idx[p] = (int)nodes.size();
            nodes.push_back(p);
        }
    };
    addNode(xi, yi);
    addNode(xj, yj);
    addNode(xi, yj);
    addNode(xj, yi);
    for (ll a : Aset) {
        addNode(a, yi);
        addNode(a, yj);
    }
    for (ll b : Bset) {
        addNode(xi, b);
        addNode(xj, b);
    }
    for (ll a : Aset)
        for (ll b : Bset) addNode(a, b);

    int n = (int)nodes.size();
    auto edgeW = [&](int i, int j) -> ll {
        ll x1 = nodes[i].first, y1 = nodes[i].second;
        ll x2 = nodes[j].first, y2 = nodes[j].second;
        __int128 best = (__int128)W * (llabs(x1 - x2) + llabs(y1 - y2)); // walk
        if (x1 == x2 && ((x1 % V) + V) % V == 0)
            best = min(best, (__int128)llabs(y1 - y2)); // ride on vertical lane
        if (y1 == y2 && ((y1 % H) + H) % H == 0)
            best = min(best, (__int128)llabs(x1 - x2)); // ride on horizontal lane
        return best > LIM ? LIM : (ll)best;
    };

    // Dijkstra, O(n^2) with n <= 36.
    vector<ll> dist(n, LIM);
    vector<char> used(n, 0);
    dist[0] = 0;
    for (int it = 0; it < n; ++it) {
        int u = -1;
        for (int i = 0; i < n; ++i)
            if (!used[i] && (u < 0 || dist[i] < dist[u])) u = i;
        if (u < 0 || dist[u] == LIM) break;
        used[u] = 1;
        for (int v = 0; v < n; ++v) {
            if (used[v]) continue;
            ll w = edgeW(u, v);
            __int128 nd = (__int128)dist[u] + w;
            if (nd < dist[v]) dist[v] = nd > LIM ? LIM : (ll)nd;
        }
    }

    cout << dist[1] << '\n';
    return 0;
}
