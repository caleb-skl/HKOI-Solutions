#include <bits/stdc++.h>
using namespace std;

// M2421 Hat Traveller (the stable variant: roads take 1 time unit,
// changing hats takes 1, a road controlled by group x requires hat
// x, uncontrolled roads accept any hat, the first hat is free).
// Shortest times are computed in the (town, hat) state graph: riding
// a road of colour h or 0 keeps the hat, and changing hats is routed
// through a per-town auxiliary state ((town,h) -> aux costs 1,
// aux -> (town,h) costs 0) so a change costs exactly 1. An optimal
// route never repeats a town (a cycle costs at least 2 road units
// and saves at most a 1-unit change), so all distances are at most
// 2N-2 and Dial's bucket Dijkstra applies. One run per distinct
// query source, stopping once all of that source's targets are
// settled.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M, K;
    if (!(cin >> N >> M >> K)) return 0;
    vector<vector<int>> wild(N + 1);
    unordered_map<long long, vector<int>> col;
    col.reserve(2 * M);
    for (int i = 0; i < M; i++) {
        int U, V, X; cin >> U >> V >> X;
        if (X == 0) { wild[U].push_back(V); wild[V].push_back(U); }
        else {
            col[((long long)U << 32) | (unsigned)X].push_back(V);
            col[((long long)V << 32) | (unsigned)X].push_back(U);
        }
    }
    int Q; cin >> Q;
    vector<int> S(Q), T(Q);
    unordered_map<int, vector<int>> queriesFrom;
    for (int j = 0; j < Q; j++) {
        cin >> S[j] >> T[j];
        queriesFrom[S[j]].push_back(j);
    }
    vector<long long> ans(Q);
    int W = K + 2; // hat slots 1..K, aux = K+1
    vector<int> dist((N + 1) * W);
    const int INF = 1e9;
    int maxD = 2 * N;
    vector<vector<int>> buckets(maxD + 1);
    vector<int> bestAns(N + 1);
    vector<char> targetDone(N + 1);
    for (auto &[src, qidxs] : queriesFrom) {
        fill(dist.begin(), dist.end(), INF);
        for (auto &b : buckets) b.clear();
        unordered_set<int> targets;
        for (int j : qidxs) targets.insert(T[j]);
        for (int t : targets) { bestAns[t] = INF; targetDone[t] = 0; }
        int remaining = (int)targets.size();
        auto relax = [&](int state, int d) {
            if (d < dist[state] && d <= maxD) { dist[state] = d; buckets[d].push_back(state); }
        };
        for (int h = 1; h <= K; h++) relax(src * W + h, 0);
        for (int d = 0; d <= maxD && remaining > 0; d++) {
            auto &b = buckets[d];
            for (size_t bi = 0; bi < b.size(); bi++) {
                int state = b[bi];
                if (dist[state] != d) continue;
                int v = state / W, h = state % W;
                if (h == K + 1) { // aux: leave with any hat at cost 0
                    for (int hh = 1; hh <= K; hh++) relax(v * W + hh, d);
                } else {
                    // ride roads of colour h or 0
                    for (int to : wild[v]) relax(to * W + h, d + 1);
                    auto it = col.find(((long long)v << 32) | (unsigned)h);
                    if (it != col.end()) for (int to : it->second) relax(to * W + h, d + 1);
                    // change hat via aux
                    relax(v * W + (K + 1), d + 1);
                    // target bookkeeping
                    if (targets.count(v) && !targetDone[v]) {
                        if (d < bestAns[v]) bestAns[v] = d;
                    }
                }
            }
            // a target is settled once the current level exceeds its best
            for (int t : targets) if (!targetDone[t] && bestAns[t] < d) { targetDone[t] = 1; remaining--; }
            // also settle targets whose every hat state has been popped is implied by the level rule
            if (d == maxD) break;
        }
        for (int j : qidxs) ans[j] = bestAns[T[j]];
    }
    for (int j = 0; j < Q; j++) cout << ans[j] << "\n";
    return 0;
}
