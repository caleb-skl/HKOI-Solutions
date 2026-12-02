// M1632 RB the Villager
// Cost model (forced by the samples; see README): a journey is divided into
// trips, each trip being a maximal run of consecutive trains whose total
// length is at most L; the cost of a journey is the number of trips.
// Minimising the number of trips is a shortest-path problem with
// lexicographic labels (trips started, length of the current open trip).
// An open length of 0 (start of the journey, or just after a single train
// longer than L) behaves exactly like a full trip of length L, so it is
// stored as L. Transitions are monotone in the label order, so Dijkstra's
// algorithm over the pair labels is exact.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    long long L;
    if (!(cin >> N >> M >> L)) return 0;
    vector<vector<pair<int, long long>>> adj(N + 1);
    for (int i = 0; i < M; i++) {
        int a, b;
        long long c;
        cin >> a >> b >> c;
        adj[a].push_back({b, c});
        adj[b].push_back({a, c});
    }
    const long long INF = (1LL << 60);
    vector<long long> seg(N + 1, INF), open(N + 1, L);
    using Node = tuple<long long, long long, int>; // (segments, openKey, vertex)
    priority_queue<Node, vector<Node>, greater<Node>> pq;
    seg[1] = 0;
    open[1] = L; // no open trip == a full trip
    pq.push({0, L, 1});
    while (!pq.empty()) {
        auto [s, d, v] = pq.top();
        pq.pop();
        if (s != seg[v] || d != open[v]) continue;
        for (auto [to, c] : adj[v]) {
            long long ns, nd;
            if (d + c <= L) {
                ns = s;
                nd = d + c;
            } else {
                ns = s + 1;
                nd = (c > L ? L : c); // a single train longer than L closes at once
            }
            if (ns < seg[to] || (ns == seg[to] && nd < open[to])) {
                seg[to] = ns;
                open[to] = nd;
                pq.push({ns, nd, to});
            }
        }
    }
    for (int v = 2; v <= N; v++) {
        cout << seg[v] << "\n";
    }
    return 0;
}
