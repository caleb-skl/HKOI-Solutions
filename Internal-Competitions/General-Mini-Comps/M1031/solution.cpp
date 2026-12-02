// M1031 Camping
// Choose one item from each of N categories to maximise the sum
// of the chosen items' usefulness plus every bonus v_j whose
// listed (category, item) pairs are all chosen.  There are at
// most K = 10 bonuses, so enumerate the subsets S of bonuses to
// insist on: if the pairs required by S are consistent (no
// category forced to two different items), the best completion
// takes the forced items and the per-category maximum elsewhere,
// scoring base(S) + sum of v_j over S.  Every achievable choice
// is scored at least its true value at S = the set of bonuses it
// achieves, and every S gives a real choice achieving at least
// the bonuses in S (all v_j >= 0), so the maximum over S is the
// optimum.
#include <bits/stdc++.h>
using namespace std;
using int64 = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<vector<int64>> u(N, vector<int64>(M));
    vector<int64> rowMax(N, 0);
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            cin >> u[i][j];
            rowMax[i] = max(rowMax[i], u[i][j]);
        }
    }
    int K;
    cin >> K;
    struct Bonus { int64 v; vector<pair<int, int>> pairs; };
    vector<Bonus> b(K);
    for (int j = 0; j < K; j++) {
        int k;
        cin >> k >> b[j].v;
        for (int t = 0; t < k; t++) {
            int c, it;
            cin >> c >> it;
            b[j].pairs.push_back({c - 1, it - 1});
        }
    }
    int64 best = 0;
    vector<int> forced(N);
    for (int mask = 0; mask < (1 << K); mask++) {
        fill(forced.begin(), forced.end(), -1);
        bool ok = true;
        int64 total = 0;
        for (int j = 0; j < K && ok; j++) {
            if (!(mask & (1 << j))) continue;
            total += b[j].v;
            for (auto [c, it] : b[j].pairs) {
                if (forced[c] == -1) forced[c] = it;
                else if (forced[c] != it) { ok = false; break; }
            }
        }
        if (!ok) continue;
        for (int i = 0; i < N; i++) total += (forced[i] >= 0 ? u[i][forced[i]] : rowMax[i]);
        best = max(best, total);
    }
    cout << best << "\n";
    return 0;
}
