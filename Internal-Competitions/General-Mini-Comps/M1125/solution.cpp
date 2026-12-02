// M1125 Jump Across the River
// Positions 0..N; position i has a rock iff the i-th input
// character is '#'.  Dr Jones jumps forwards or backwards by
// exactly his current interval L, always landing on a rock.  The
// statement never defines K, but the sample forces it to be the
// maximum interval: 1 <= L <= K (with K unbounded the sample would
// be 0 -- set L = 5 and jump straight across -- not 1).  Choosing
// the initial interval is free; each change of interval costs 1
// energy, whatever the size of the change.  Minimise the energy to
// reach position N.
// State (position, interval) with 0-1 BFS: jumping keeps the cost,
// switching interval at the current rock costs 1.  If N is
// unreachable, output -1 (the statement does not cover this case).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, K;
    if (!(cin >> N >> K)) return 0;
    string s;
    cin >> s;
    vector<char> rock(N + 1, 0);
    for (int i = 0; i <= N && i < (int)s.size(); i++) rock[i] = (s[i] == '#');
    const int INF = 1e9;
    // dist[pos][L], L = 1..K
    vector<vector<int>> dist(N + 1, vector<int>(K + 1, INF));
    deque<pair<int, int>> dq;
    for (int L = 1; L <= K; L++) {
        dist[0][L] = 0;
        dq.push_back({0, L});
    }
    while (!dq.empty()) {
        auto [p, L] = dq.front(); dq.pop_front();
        int d = dist[p][L];
        // jump with the same interval (cost 0)
        for (int np : {p - L, p + L}) {
            if (0 <= np && np <= N && rock[np] && dist[np][L] > d) {
                dist[np][L] = d;
                dq.push_front({np, L});
            }
        }
        // change interval (cost 1)
        for (int L2 = 1; L2 <= K; L2++) {
            if (L2 != L && dist[p][L2] > d + 1) {
                dist[p][L2] = d + 1;
                dq.push_back({p, L2});
            }
        }
    }
    int ans = INF;
    for (int L = 1; L <= K; L++) ans = min(ans, dist[N][L]);
    cout << (ans == INF ? -1 : ans) << "\n";
    return 0;
}
