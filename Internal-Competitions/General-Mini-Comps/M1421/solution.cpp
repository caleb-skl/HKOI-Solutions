// M1421 Trade Zone
// Cities 1..n are split into k consecutive zones of sizes c_1..c_k.
// The law requires a 0-cost path between every pair of cities in the
// same zone (intermediate cities may lie anywhere; costs are
// non-negative, so a 0-cost path uses only 0-cost roads). Check this
// with a DSU over 0-cost roads only. If it holds, the minimum travel
// cost between zones is the graph distance between their city sets:
// run a multi-source Dijkstra from each zone (k <= 100) and take the
// minimum distance to each other zone's cities (-1 if unreachable).
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll INF = (ll)4e18;

struct DSU {
    vector<int> p, r;
    DSU(int n = 0) { init(n); }
    void init(int n) { p.resize(n); r.assign(n, 0); iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;
        if (r[a] < r[b]) swap(a, b);
        p[b] = a;
        if (r[a] == r[b]) r[a]++;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, k;
    if (!(cin >> n >> m >> k)) return 0;
    vector<int> c(k);
    for (int i = 0; i < k; i++) cin >> c[i];
    vector<int> zoneOf(n);
    vector<vector<int>> zoneCities(k);
    int pos = 0;
    for (int z = 0; z < k; z++) {
        for (int t = 0; t < c[z]; t++) {
            zoneOf[pos] = z;
            zoneCities[z].push_back(pos);
            pos++;
        }
    }
    struct E { int to; ll w; };
    vector<vector<E>> adj(n);
    DSU dsu(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        ll x;
        cin >> u >> v >> x;
        --u; --v;
        adj[u].push_back({v, x});
        adj[v].push_back({u, x});
        if (x == 0) dsu.unite(u, v);
    }
    for (int z = 0; z < k; z++) {
        int root = dsu.find(zoneCities[z][0]);
        for (int city : zoneCities[z]) {
            if (dsu.find(city) != root) {
                cout << "No\n";
                return 0;
            }
        }
    }
    cout << "Yes\n";
    vector<ll> dist(n);
    vector<vector<ll>> d(k, vector<ll>(k, -1));
    using pli = pair<ll, int>;
    for (int z = 0; z < k; z++) {
        fill(dist.begin(), dist.end(), INF);
        priority_queue<pli, vector<pli>, greater<pli>> pq;
        for (int city : zoneCities[z]) {
            dist[city] = 0;
            pq.push({0, city});
        }
        vector<ll> zoneDist(k, INF);
        zoneDist[z] = 0;
        vector<char> zoneSet(k, 0);
        zoneSet[z] = 1;
        int zonesDone = 1;
        while (!pq.empty() && zonesDone < k) {
            auto [du, u] = pq.top(); pq.pop();
            if (du != dist[u]) continue;
            int uz = zoneOf[u];
            if (!zoneSet[uz]) {
                zoneSet[uz] = 1;
                zoneDist[uz] = du; // first finalised city of this zone
                zonesDone++;
            }
            for (auto e : adj[u]) {
                if (dist[e.to] > du + e.w) {
                    dist[e.to] = du + e.w;
                    pq.push({dist[e.to], e.to});
                }
            }
        }
        for (int j = 0; j < k; j++) {
            d[z][j] = (zoneDist[j] == INF ? -1 : zoneDist[j]);
        }
    }
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            if (j) cout << ' ';
            cout << d[i][j];
        }
        cout << "\n";
    }
    return 0;
}
