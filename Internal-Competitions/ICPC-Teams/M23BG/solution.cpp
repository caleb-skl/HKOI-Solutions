// M23BG Generating Function
// Append strings T_i (unlimited reuse) to build W so that S is a
// subsequence of W, minimising the number of appends. The state
// is the matched prefix length p of S; appending T_i advances p
// deterministically to f_i(p) (greedy scan of T_i), and f_i is
// monotone in p. Greedy is optimal: if an optimal first append
// reaches q* <= q = max_i f_i(p), any continuation from q* also
// works from q by monotonicity, finishing no later. So repeatedly
// append the string that advances the match most; if none
// advances, the answer is -1. Each f_i(p) is evaluated with
// per-character occurrence lists and binary search; since every
// candidate advance is at most the chosen one, the total work is
// O(K * |S| log |T|).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    if (!(cin >> S)) return 0;
    int K;
    cin >> K;
    vector<string> T(K);
    for (int i = 0; i < K; i++) cin >> T[i];
    int n = (int)S.size();
    // occ[i][c] = sorted positions of character c in T_i.
    vector<array<vector<int>, 26>> occ(K);
    for (int i = 0; i < K; i++) {
        for (int j = 0; j < (int)T[i].size(); j++)
            occ[i][T[i][j] - 'a'].push_back(j);
    }
    auto advance = [&](int i, int p) {
        int cur = -1;  // position inside T_i
        int q = p;
        while (q < n) {
            const vector<int> &v = occ[i][S[q] - 'a'];
            auto it = upper_bound(v.begin(), v.end(), cur);
            if (it == v.end()) break;
            cur = *it;
            q++;
        }
        return q;
    };
    int p = 0;
    long long steps = 0;
    while (p < n) {
        int best = p;
        for (int i = 0; i < K; i++) best = max(best, advance(i, p));
        if (best == p) {
            cout << -1 << "\n";
            return 0;
        }
        p = best;
        steps++;
    }
    cout << steps << "\n";
    return 0;
}
