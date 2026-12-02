// M1739 How to Run Fast
// The statement's highway/lane paragraph has no encoding in
// the input (each road gives only a_i, b_i, t_i), and all
// five samples — including their counts and the printed
// explanation for Sample 1, which speaks only of walking —
// match plain shortest-path counting with edge weight t_i:
// run Dijkstra from city 1 and count the number of shortest
// paths to every other city, modulo 1e9+7; parallel edges
// count separately and unreachable cities give 0.
#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007LL;
const long long INF = (long long)4e18;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<vector<pair<int,long long>>> adj(N + 1);
    for (int i = 0; i < M; i++) {
        int a, b;
        long long t;
        cin >> a >> b >> t;
        if (a < 1 || a > N || b < 1 || b > N) continue;
        adj[a].push_back({b, t});
        adj[b].push_back({a, t});
    }
    vector<long long> dist(N + 1, INF), ways(N + 1, 0);
    dist[1] = 0;
    ways[1] = 1;
    using pli = pair<long long,int>;
    priority_queue<pli, vector<pli>, greater<pli>> pq;
    pq.push({0, 1});
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d != dist[u]) continue;
        for (auto [v, w] : adj[u]) {
            if (dist[v] > d + w) {
                dist[v] = d + w;
                ways[v] = ways[u];
                pq.push({dist[v], v});
            } else if (dist[v] == d + w) {
                ways[v] = (ways[v] + ways[u]) % MOD;
            }
        }
    }
    for (int v = 2; v <= N; v++) {
        if (v > 2) cout << ' ';
        cout << (dist[v] == INF ? 0 : ways[v]);
    }
    if (N >= 2) cout << "\n";
    return 0;
}
