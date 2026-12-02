#include <bits/stdc++.h>
using namespace std;

// PL24L: work with the delay d_i = (arrival time at lane i) - i.
// With s_i = T_i - i, the rules become:
//   - keep (choice R, or L without trigger): d stays the same;
//   - wait (choice L, triggers iff d in [s_{i+1} - 3, s_{i+1}]):
//     d becomes s_{i+1} + 1 (you step onto lane i+1 at time T_{i+1} + 1);
//   - you are hit on lane i iff d_i <= s_i and d_{i+1} >= s_i
//     (so arriving with d_i = s_i is always fatal, and while
//     d_i < s_i the next delay must stay < s_i);
//   - the final step off lane N is safe iff d_N != s_N.
// Forward reachable-set DP over delays with parent pointers.
// Pruning: a delay at lane i is INERT if no future lane j > i has
// s_j in [d, d+3] (it can never trigger another wait). An inert delay
// can only finish by keeping forever, which works iff it avoids every
// future s_j; all such inert delays are interchangeable, so at most
// one is kept (and inert delays that meet a future s_j are dropped).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<long long> s(N + 2, 0);
    for (int i = 1; i <= N; i++) {
        long long T; cin >> T;
        s[i] = T - i;
    }
    // futureS: multiset of s_{i+1..N} for the current lane i
    multiset<long long> futureS;
    for (int i = 1; i <= N; i++) futureS.insert(s[i]);
    vector<unordered_map<long long, pair<long long,char>>> par(N + 1);
    set<long long> cur = {0}, nxt;
    for (int i = 0; i < N; i++) {
        // prune inert delays in cur (arrival delays at lane i);
        // futureS currently holds s_{i+1..N}
        if (cur.size() > 1) {
            set<long long> kept;
            long long inertRep = LLONG_MIN; // representative inert delay
            for (long long d : cur) {
                auto it = futureS.lower_bound(d);
                bool active = (it != futureS.end() && *it <= d + 3);
                if (active) kept.insert(d);
                else if (futureS.find(d) == futureS.end())
                    inertRep = d; // inert and avoids all future s_j
            }
            if (inertRep != LLONG_MIN) kept.insert(inertRep);
            cur.swap(kept);
            if (cur.empty()) { cout << "Impossible\n"; return 0; }
        }
        nxt.clear();
        for (long long d : cur) {
            // keep: d' = d (letter R); illegal iff d == s_i (hit on lane i)
            if (i == 0 || d != s[i]) {
                if (par[i + 1].find(d) == par[i + 1].end())
                    par[i + 1][d] = {d, 'R'};
                nxt.insert(d);
            }
            // wait: triggers iff d in [s_{i+1} - 3, s_{i+1}]
            long long sn = s[i + 1];
            if (d >= sn - 3 && d <= sn) {
                long long d2 = sn + 1;
                bool hit = (i >= 1 && d <= s[i] && d2 >= s[i]);
                if (!hit) {
                    if (par[i + 1].find(d2) == par[i + 1].end())
                        par[i + 1][d2] = {d, 'L'};
                    nxt.insert(d2);
                }
            }
        }
        cur.swap(nxt);
        if (cur.empty()) { cout << "Impossible\n"; return 0; }
        // lane i+1 is no longer "future" for the next iteration
        auto it = futureS.find(s[i + 1]);
        if (it != futureS.end()) futureS.erase(it);
    }
    long long dend = -1;
    for (long long d : cur)
        if (d != s[N]) { dend = d; break; }
    if (dend < 0) { cout << "Impossible\n"; return 0; }
    string ans(N, 'R');
    long long d = dend;
    for (int i = N; i >= 1; i--) {
        auto it = par[i].find(d);
        ans[i - 1] = it->second.second;
        d = it->second.first;
    }
    cout << ans << "\n";
    return 0;
}
