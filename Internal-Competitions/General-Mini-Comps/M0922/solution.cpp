// M0922 Simple 123
// Directed graph on cities 1..N: there is a road from X to P of
// length z + 1 exactly when z = (aX + P) mod b satisfies z < 3
// (the rule is asymmetric in X and P, so roads are directed).
// Edge weights are 1, 2 or 3, so Dijkstra runs with Dial's
// bucket method: pending distances always span at most the
// maximum edge weight, so four circular buckets (distance mod
// 4) suffice.  Out-edges are generated on the fly: from X, the
// targets are the P in [1, N] with P == r - aX (mod b) for
// r = 0, 1, 2.  Output the distance from S to E, or -1.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    long long a, b;
    int S, E;
    if (!(cin >> N)) return 0;
    cin >> a >> b;
    cin >> S >> E;
    const int INF = INT_MAX;
    vector<int> dist(N + 1, INF);
    vector<int> bucket[4];
    dist[S] = 0;
    bucket[0].push_back(S);
    long long entries = 1; // entries currently sitting in the buckets
    int cur = 0;           // current distance being processed
    while (entries > 0) {
        if (bucket[cur & 3].empty()) { cur++; continue; }
        int u = bucket[cur & 3].back();
        bucket[cur & 3].pop_back();
        entries--;
        if (dist[u] != cur) continue; // stale entry, superseded by a shorter one
        if (u == E) break;
        long long aX = a * (long long)u;
        for (int r = 0; r < 3; r++) {
            long long p0 = (r - aX) % b;
            if (p0 < 0) p0 += b;
            // targets P = p0, p0 + b, p0 + 2b, ... in [1, N]; P = 0 is not a city
            long long start = (p0 == 0 ? b : p0);
            for (long long P = start; P <= N; P += b) {
                int nd = cur + r + 1;
                if (nd < dist[(size_t)P]) {
                    dist[(size_t)P] = nd;
                    bucket[nd & 3].push_back((int)P);
                    entries++;
                }
            }
        }
    }
    cout << (dist[E] == INF ? -1 : dist[E]) << "\n";
    return 0;
}
