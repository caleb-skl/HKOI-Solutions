// M1844 Spiderman and lamp posts
// Geometry (posts 1-indexed, post i at x = i-1 with top (i-1, h_i)).
// A swing from the top of post i (height H = h_i) attaches to post j
// at height H_2 <= h_j and lands at post i' = 2j - i at height H, so
// h_{i'} must equal H.  Every condition is a lower bound on H_2 (the
// arc height at any intermediate post increases with H_2, and the
// ground clearance L <= H_2 does too), so attach at the top: H_2 = h_j.
// With d = j - i and L^2 = d^2 + (H - h_j)^2, the swing is feasible iff
//   (a) every intermediate post k (k != j) has h_k < H (the arc sags
//       below H between the endpoints) and h_k < h_j (the arc stays
//       below h_j near the centre);
//   (b) ground: L <= h_j, i.e. d^2 + H^2 <= 2*H*h_j (equality allowed:
//       the arc's lowest point is directly below the attachment post,
//       and Sample 1 has L = h_j = 1 and succeeds);
//   (c) clearance: for every intermediate k != j,
//       (k-j)^2 + (h_k - h_j)^2 > L^2 -- the circle around the
//       attachment point must not reach the top of post k.
// Candidate pairs: for each height value, only consecutive occurrences
// can pair up, plus a skip-one pair whose middle occurrence is exactly
// the centre (any wider pair has a same-height intermediate post that
// is not the attachment post and blocks the swing by (a)).
// Feasibility is checked with a sparse-table range maximum for (a)
// and an outward scan from j for (c) that stops once (k-j)^2 > L^2.
// Edges go from lower to higher indices, so one forward pass gives the
// minimum number of swings.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int N;
        cin >> N;
        vector<long long> h(N + 2, 0);
        for (int i = 1; i <= N; i++) cin >> h[i];
        if (N == 1) {
            cout << 0 << "\n";
            continue;
        }
        // Sparse table for RMQ max
        int LOG = 1;
        while ((1 << LOG) <= N) LOG++;
        vector<vector<long long>> st(LOG, vector<long long>(N + 2, 0));
        for (int i = 1; i <= N; i++) st[0][i] = h[i];
        for (int k = 1; k < LOG; k++)
            for (int i = 1; i + (1 << k) - 1 <= N; i++)
                st[k][i] = max(st[k - 1][i], st[k - 1][i + (1 << (k - 1))]);
        vector<int> lg(N + 2, 0);
        for (int i = 2; i <= N + 1; i++) lg[i] = lg[i / 2] + 1;
        auto rangeMax = [&](int l, int r) -> long long {
            if (l > r) return 0;
            int k = lg[r - l + 1];
            return max(st[k][l], st[k][r - (1 << k) + 1]);
        };
        // Candidate pairs per height value
        vector<pair<long long, int>> byH;
        byH.reserve(N);
        for (int i = 1; i <= N; i++) byH.emplace_back(h[i], i);
        sort(byH.begin(), byH.end());
        vector<vector<int>> adj(N + 2);
        auto consider = [&](int i, int ip) {
            if ((i + ip) % 2 != 0) return;
            int j = (i + ip) / 2;
            if (j <= i || j >= ip) return;
            long long H = h[i];
            long long hj = h[j];
            long long d = j - i;
            // (a) intermediate heights
            long long mx = max(rangeMax(i + 1, j - 1), rangeMax(j + 1, ip - 1));
            if (mx >= min(H, hj)) return;
            // (b) ground
            __int128 L2 = (__int128)d * d + (__int128)(H - hj) * (H - hj);
            if (L2 > (__int128)hj * hj) return;
            // (c) clearance: scan outward from j
            for (long long delta = 1; delta < d; delta++) {
                if ((__int128)delta * delta > L2) break;
                for (int sgn = -1; sgn <= 1; sgn += 2) {
                    long long k = j + sgn * delta;
                    if (k <= i || k >= ip) continue;
                    __int128 dist2 = (__int128)delta * delta + (__int128)(h[k] - hj) * (h[k] - hj);
                    if (dist2 <= L2) return;
                }
            }
            adj[i].push_back(ip);
        };
        for (size_t a = 0; a < byH.size(); ) {
            size_t b = a;
            while (b < byH.size() && byH[b].first == byH[a].first) b++;
            // positions byH[a..b)
            for (size_t t = a; t + 1 < b; t++) consider(byH[t].second, byH[t + 1].second);
            for (size_t t = a; t + 2 < b; t++) {
                int i = byH[t].second, mid = byH[t + 1].second, ip = byH[t + 2].second;
                if (i + ip == 2 * mid) consider(i, ip);
            }
            a = b;
        }
        const int INF = 1e9;
        vector<int> dist(N + 2, INF);
        dist[1] = 0;
        for (int i = 1; i <= N; i++) {
            if (dist[i] == INF) continue;
            for (int ip : adj[i]) dist[ip] = min(dist[ip], dist[i] + 1);
        }
        cout << (dist[N] == INF ? -1 : dist[N]) << "\n";
    }
    return 0;
}
