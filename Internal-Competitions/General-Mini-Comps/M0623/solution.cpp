// M0623 Constructing BST
// Lexicographically smallest permutation of 1..N whose
// insertion-built BST has height at most H (empty tree height
// 0), or 0 if impossible (N > 2^H - 1).
//
// The tree built from any prefix is a BST; its empty child
// slots are intervals (lo, hi) of still-unused keys, each with
// a remaining height budget b.  A slot's keys are exactly the
// unused keys inside it, and it can hold them iff their count
// is at most cap(b) = 2^b - 1.  Placing x in a slot splits it
// into (lo, x) and (x, hi) with budget b - 1, so x is feasible
// in the slot iff both sides fit: x - lo - 1 <= cap(b-1) and
// hi - x - 1 <= cap(b-1).  The smallest feasible key in a slot
// is therefore max(lo + 1, hi - 1 - cap(b-1)), feasibility in
// one slot never affects another, and the lexicographically
// smallest sequence repeatedly takes the smallest candidate
// over all slots (a priority queue) and splits that slot.
// Worked example from the statement: N = 4, H = 3 -> 1 3 2 4.
#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const i64 INFLL = (i64)4e18;

static i64 capH(int h) {
    if (h <= 0) return 0;
    if (h >= 62) return INFLL;
    return (i64)((1ULL << h) - 1);
}

struct Slot {
    i64 lo, hi; // exclusive key bounds; keys lo+1 .. hi-1 unused
    int budget;
    i64 cand;   // smallest feasible key in this slot
    bool operator<(Slot const& o) const {
        // reversed for min-heap via priority_queue
        return cand > o.cand;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    i64 N;
    int H;
    if (!(cin >> N >> H)) return 0;
    if (N > capH(H)) {
        cout << 0 << "\n";
        return 0;
    }
    priority_queue<Slot> pq;
    auto pushSlot = [&](i64 lo, i64 hi, int budget) {
        if (hi - lo <= 1) return; // empty interval
        i64 cand = max(lo + 1, hi - 1 - capH(budget - 1));
        pq.push({lo, hi, budget, cand});
    };
    pushSlot(0, N + 1, H);
    vector<i64> ans;
    ans.reserve((size_t)N);
    vector<char> alive; // slots are validated by (lo, hi, budget) identity in a set
    set<tuple<i64, i64, int>> live;
    live.insert({0, N + 1, H});
    while (!pq.empty()) {
        Slot s = pq.top(); pq.pop();
        if (!live.count({s.lo, s.hi, s.budget})) continue; // stale
        live.erase({s.lo, s.hi, s.budget});
        i64 x = s.cand;
        ans.push_back(x);
        i64 los[2] = {s.lo, x};
        i64 his[2] = {x, s.hi};
        for (int k = 0; k < 2; k++) {
            if (his[k] - los[k] > 1) {
                live.insert({los[k], his[k], s.budget - 1});
                i64 cand = max(los[k] + 1, his[k] - 1 - capH(s.budget - 2));
                pq.push({los[k], his[k], s.budget - 1, cand});
            }
        }
    }
    if ((i64)ans.size() != N) { // cannot happen when N <= capH(H)
        cout << 0 << "\n";
        return 0;
    }
    for (i64 i = 0; i < N; i++) {
        if (i) cout << ' ';
        cout << ans[i];
    }
    cout << "\n";
    return 0;
}
