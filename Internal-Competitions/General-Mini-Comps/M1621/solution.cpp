// M1621 Unsorting a Sequence
// Insert exactly L - N positive integers (<= 1e9) into a so
// the result is NOT non-decreasing and lexicographically
// smallest.  If a is already not non-decreasing, every
// insertion stays non-sorted, and the smallest result is
// (L - N) ones followed by a.  If a is non-decreasing and
// L == N there is no solution.  Otherwise build greedily:
// at each position try candidate values in increasing order
// (insert 1, place next a_i, insert 2, insert a_i + 1) and
// take the first whose resulting state can still be
// completed with a descent (see feasible()).
#include <bits/stdc++.h>
using namespace std;
const long long INF64 = (long long)4e18;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, L;
    if (!(cin >> N >> L)) return 0;
    vector<long long> a(N);
    for (int i = 0; i < N; i++) cin >> a[i];
    int K = L - N;
    bool sorted = true;
    for (int i = 1; i < N; i++) if (a[i] < a[i - 1]) sorted = false;
    if (!sorted) {
        vector<long long> out;
        for (int i = 0; i < K; i++) out.push_back(1);
        for (auto x : a) out.push_back(x);
        for (int t = 0; t < L; t++) cout << out[t] << (t + 1 == L ? '\n' : ' ');
        return 0;
    }
    if (K == 0) {
        cout << "No solution\n";
        return 0;
    }
    // greedy construction; state: i placed of a, r inserts left,
    // prev value placed (or none), desc = descent already present
    auto feasible = [&](int i, int r, long long prev, bool hasPrev, bool desc) -> bool {
        if (desc) return true;
        if (hasPrev && i < N && prev > a[i]) return true;  // descent when a[i] is placed
        if (r == 0) return false;
        if (hasPrev && prev > 1) return true;              // insert 1 next
        if (r >= 2) return true;                           // insert 2, then 1
        // r == 1
        if (a[N - 1] > 1) return true;                     // reach a big a_j, insert 1 after it
        if (i < N && a[i] < 1000000000LL) return true;     // insert a[i] + 1 just before a[i]
        return false;
    };
    vector<long long> out;
    out.reserve(L);
    int i = 0, r = K;
    long long prev = 0;
    bool hasPrev = false, desc = false;
    while ((int)out.size() < L) {
        struct Cand { long long val; int kind; }; // kind: 0 = insert val, 1 = place a[i]
        vector<Cand> cands;
        if (r >= 1) cands.push_back({1, 0});
        if (i < N) cands.push_back({a[i], 1});
        if (r >= 1) cands.push_back({2, 0});
        if (r >= 1 && i < N && a[i] < 1000000000LL) cands.push_back({a[i] + 1, 0});
        sort(cands.begin(), cands.end(), [](const Cand& x, const Cand& y) {
            if (x.val != y.val) return x.val < y.val;
            // value 1: insert first; value >= 2: place first
            if (x.val == 1) return x.kind < y.kind;
            return x.kind > y.kind;
        });
        bool progressed = false;
        for (auto c : cands) {
            int ni = i, nr = r;
            bool ndesc = desc;
            if (c.kind == 0) {
                nr = r - 1;
                if (hasPrev && prev > c.val) ndesc = true;
            } else {
                ni = i + 1;
                if (hasPrev && prev > c.val) ndesc = true;
            }
            if (feasible(ni, nr, c.val, true, ndesc)) {
                out.push_back(c.val);
                i = ni; r = nr; prev = c.val; hasPrev = true; desc = ndesc;
                progressed = true;
                break;
            }
        }
        if (!progressed) { // should not happen when a solution exists
            cout << "No solution\n";
            return 0;
        }
    }
    for (int t = 0; t < L; t++) cout << out[t] << (t + 1 == L ? '\n' : ' ');
    return 0;
}
