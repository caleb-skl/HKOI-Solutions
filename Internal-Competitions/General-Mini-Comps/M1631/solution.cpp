// M1631 A Strange Elevator
// Floors 1..S; pressing button +a_i moves up a_i floors (a move that would
// pass S/F is skipped). A floor is reachable iff it is a non-negative
// integer combination of the a_i. Output the sum of unreachable floors.
//
// Let m = min a_i and dist[r] = the smallest reachable floor congruent to
// r (mod m), found by Dijkstra on the residue graph mod m (from residue
// r, button a leads to (r + a) mod m with cost a). A floor x is then
// reachable iff dist[x mod m] <= x. For each residue, the reachable
// floors up to S form an arithmetic progression, summed in O(1) each.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long S;
    int N;
    if (!(cin >> S >> N)) return 0;
    vector<long long> a(N);
    long long mn = LLONG_MAX;
    for (int i = 0; i < N; i++) {
        cin >> a[i];
        mn = min(mn, a[i]);
    }
    __int128 total = (__int128)S * (S + 1) / 2; // sum of floors 1..S
    if (N == 0) {
        long long out = (long long)total;
        cout << out << "\n";
        return 0;
    }
    int m = (int)mn;
    // For each residue mod m keep only the smallest button with that
    // residue: a larger button with the same residue is dominated.
    const long long INF = (1LL << 62);
    vector<long long> best(m, INF);
    for (long long v : a) best[v % m] = min(best[v % m], v);
    vector<long long> w;
    for (long long v : best) if (v != INF) w.push_back(v);
    vector<long long> dist(m, INF);
    dist[0] = 0;
    using pli = pair<long long, int>;
    priority_queue<pli, vector<pli>, greater<pli>> pq;
    pq.push({0, 0});
    while (!pq.empty()) {
        auto [d, r] = pq.top();
        pq.pop();
        if (d != dist[r]) continue;
        for (long long v : w) {
            int nr = (int)((r + v) % m);
            long long nd = d + v;
            if (nd < dist[nr]) {
                dist[nr] = nd;
                pq.push({nd, nr});
            }
        }
    }
    __int128 reachSum = 0;
    for (int r = 0; r < m; r++) {
        long long d = dist[r];
        if (d == INF || d > S) continue;
        // floors d, d+m, d+2m, ... <= S (floor 0 contributes nothing)
        long long cnt = (S - d) / m + 1;
        __int128 series = (__int128)cnt * d + (__int128)m * cnt * (cnt - 1) / 2;
        reachSum += series;
    }
    long long answer = (long long)(total - reachSum);
    cout << answer << "\n";
    return 0;
}
