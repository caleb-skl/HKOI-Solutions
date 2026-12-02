#include <bits/stdc++.h>
using namespace std;

// T241 Introvert Seating.
// Process: person 0 sits anywhere; each later person sits at a seat maximising
// the distance to the nearest occupied seat. Given person X sits at seat Y,
// recover the lexicographically smallest valid seating order, or false.
//
// Key facts (verified against brute force for all N <= 9):
//  * The seats split into independent gaps (two end gaps, interior gaps).
//    The multiset of "labels" (label of a seat = its distance to the nearest
//    earlier seat) produced by a gap depends only on the gap's length:
//    an interior gap of length L first places a seat with label (L+1)/2 and
//    splits into lengths floor((L-1)/2), ceil((L-1)/2); an end gap of length
//    L first places its corner with label L, leaving an interior gap L-1.
//  * Labels are placed in non-increasing order (phases). Hence, for a seat s
//    with label sigma, the seats before it are: all remaining seats with
//    label > sigma, plus some of the sigma-labelled seats. The sigma-seats
//    that must precede s are its sigma-labelled ancestors in the gap's
//    splitting tree (only possible for sigma = 1); those that must follow
//    are its sigma-labelled descendants. Every count in between occurs.
//  * So s can sit exactly at time X iff for some label sigma achievable by s
//    in its current gap: G(sigma) + A <= X - placed <= G(sigma) + Tot(sigma)
//    - 1 - D, where G/Tot are the global remaining counts of labels > sigma
//    / = sigma, A = sigma-ancestors, D = sigma-descendants of s.
// The solver greedily takes the smallest feasible seat at each step before
// X (feasibility = the interval test above), then fills greedily.

namespace {

int Gn, GX, GY;

// ---- label count maps of a gap, by length (memoised by length) ----
// cntInt(L): interior gap with L empty seats. cntEnd(L): end gap, L seats.
vector<map<int, int>> memoInt, memoEnd;
vector<char> doneInt, doneEnd;

const map<int, int>& cntIntCalc(int L) {
    static const map<int, int> kEmpty;
    if (L <= 0) return kEmpty;
    if (doneInt[L]) return memoInt[L];
    doneInt[L] = 1;
    map<int, int> res;
    res[(L + 1) / 2] = 1;
    int l1 = (L - 1) / 2, l2 = (L - 1) - l1;
    for (int sub : {l1, l2}) {
        if (sub <= 0) continue;
        for (auto& kv : cntIntCalc(sub)) res[kv.first] += kv.second;
    }
    memoInt[L] = std::move(res);
    return memoInt[L];
}
const map<int, int>& cntEndCalc(int L) {
    static const map<int, int> kEmpty;
    if (L <= 0) return kEmpty;
    if (doneEnd[L]) return memoEnd[L];
    doneEnd[L] = 1;
    map<int, int> res;
    res[L] = 1;
    for (auto& kv : cntIntCalc(L - 1)) res[kv.first] += kv.second;
    memoEnd[L] = std::move(res);
    return memoEnd[L];
}
// ---- Fenwick tree over label values 1..Gn (remaining seats by label) ----
struct Fenwick {
    int n;
    vector<int> bit;
    explicit Fenwick(int n = 0) { init(n); }
    void init(int n_) { n = n_; bit.assign(n + 1, 0); }
    void add(int idx, int delta) {
        for (; idx <= n; idx += idx & -idx) bit[idx] += delta;
    }
    int sumPrefix(int idx) const {
        int s = 0;
        for (; idx > 0; idx -= idx & -idx) s += bit[idx];
        return s;
    }
};

// ---- gap state ----
// A gap is keyed by its left bounding occupied seat l (-1 = left end gap,
// whose seats are 0..r-1); r is the right bounding occupied seat (r = Gn
// means right end gap, seats l+1..Gn-1). Empty seats are strictly between.
struct GapInfo { int r; };
map<int, GapInfo> gaps;           // key l -> gap
Fenwick fw;                       // remaining label counts
bool useFw = false;               // maintain fw only while needed (pre-X)

int gapScore(int l, int r) {
    if (l == -1) return r;              // left end: length r, score = length
    if (r == Gn) return Gn - 1 - l;     // right end: score = length
    return (r - l) / 2;                 // interior
}
const map<int, int>& gapCounts(int l, int r) {
    if (l == -1) return cntEndCalc(r);
    if (r == Gn) return cntEndCalc(Gn - 1 - l);
    return cntIntCalc(r - l - 1);
}
// priority queue of gaps: highest score first, then smallest l
struct PQEntry { int score, l; };
struct PQCmp {
    bool operator()(const PQEntry& a, const PQEntry& b) const {
        if (a.score != b.score) return a.score > b.score;
        return a.l < b.l;
    }
};
set<PQEntry, PQCmp> pq;

void gapInsert(int l, int r) {
    gaps[l] = {r};
    pq.insert({gapScore(l, r), l});
    if (useFw) {
        for (auto& kv : gapCounts(l, r)) fw.add(kv.first, kv.second);
    }
}
void gapErase(int l, int r) {
    if (useFw) {
        for (auto& kv : gapCounts(l, r)) fw.add(kv.first, -kv.second);
    }
    pq.erase({gapScore(l, r), l});
    gaps.erase(l);
}
// argmax seats of a gap, ascending (1 or 2 seats)
vector<int> gapSeats(int l, int r) {
    if (l == -1) return {0};
    if (r == Gn) return {Gn - 1};
    int d = r - l;
    if (d % 2 == 0) return {(l + r) / 2};
    return {(l + r - 1) / 2, (l + r + 1) / 2};
}

// Place seat c. Returns the removed gap (l, r) for undo.
pair<int, int> placeSeat(int c) {
    if (gaps.empty()) {  // very first seat overall
        if (c > 0) gapInsert(-1, c);
        if (c < Gn - 1) gapInsert(c, Gn);
        return {-2, -2};
    }
    auto it = gaps.upper_bound(c);
    --it;  // gap with l <= c containing c
    int l = it->first, r = it->second.r;
    gapErase(l, r);
    if (l == -1) {
        if (c > 0) gapInsert(-1, c);
    } else if (c - l > 1) {
        gapInsert(l, c);
    }
    if (r == Gn) {
        if (c < Gn - 1) gapInsert(c, Gn);
    } else if (r - c > 1) {
        gapInsert(c, r);
    }
    return {l, r};
}
void unplaceSeat(int c, pair<int, int> removed) {
    int l = removed.first, r = removed.second;
    if (l == -2) {  // was the very first seat
        if (c > 0) gapErase(-1, c);
        if (c < Gn - 1) gapErase(c, Gn);
        return;
    }
    if (l == -1) {
        if (c > 0) gapErase(-1, c);
    } else if (c - l > 1) {
        gapErase(l, c);
    }
    if (r == Gn) {
        if (c < Gn - 1) gapErase(c, Gn);
    } else if (r - c > 1) {
        gapErase(c, r);
    }
    gapInsert(l, r);
}

// ---- achievable labels of seat p inside an interior gap (a, b) ----
// Option = (sigma, A, D): sigma a label p can take; A = number of ancestors
// of p (inside this gap) whose split label equals sigma; D = number of
// descendants of p whose label equals sigma.
// Verified against brute force (all gaps of diameter < 120): for sigma >= 2
// always A = D = 0 (labels strictly decrease down the splitting tree), and
// for sigma = 1, (A, D) is one of (0,0), (0,1), (1,0) — A = 1 only when p
// splits in a diameter-2 gap whose parent gap has diameter 3, D = 1 only
// when p splits in a diameter-3 gap. So only the label SET is needed for
// sigma >= 2, plus a local computation for sigma = 1.
struct Option { int sig, A, D; };

// Set of labels p can take inside gap (a, b), memoised on (a, b).
vector<int> sigmaSetInt(int a, int b, int p,
                        map<pair<int, int>, vector<int>>& memo) {
    auto key = make_pair(a, b);
    auto mit = memo.find(key);
    if (mit != memo.end()) return mit->second;
    int d = b - a, lab = d / 2;
    vector<int> mids;
    if (d % 2 == 0) mids = {(a + b) / 2};
    else mids = {(a + b - 1) / 2, (a + b + 1) / 2};
    vector<int> out;
    for (int m : mids) {
        if (p == m) {
            out.push_back(lab);
        } else if (p < m) {
            auto sub = sigmaSetInt(a, m, p, memo);
            out.insert(out.end(), sub.begin(), sub.end());
        } else {
            auto sub = sigmaSetInt(m, b, p, memo);
            out.insert(out.end(), sub.begin(), sub.end());
        }
    }
    sort(out.begin(), out.end());
    out.erase(unique(out.begin(), out.end()), out.end());
    memo[key] = out;
    return out;
}

// (A, D) pairs achievable with label 1 for p inside gap (a, b);
// parentD = diameter of the gap above (a, b) (0 if none). Explores every
// mid choice: p may split this gap (only relevant when its label is 1), or
// another mid splits first and p continues in a subgap.
void sigmaOneRec(int a, int b, int p, int parentD, set<pair<int, int>>& out) {
    int d = b - a, lab = d / 2;
    vector<int> mids;
    if (d % 2 == 0) mids = {(a + b) / 2};
    else mids = {(a + b - 1) / 2, (a + b + 1) / 2};
    for (int m : mids) {
        if (p == m) {
            if (lab == 1) {
                int A = (parentD / 2 == 1) ? 1 : 0;
                int D = (d == 3) ? 1 : 0;  // subgap lengths {0,1} vs {0,0}
                out.insert({A, D});
            }
            // lab >= 2: this branch gives p label lab, not label 1
        } else if (p < m) {
            sigmaOneRec(a, m, p, d, out);
        } else {
            sigmaOneRec(m, b, p, d, out);
        }
    }
}

// All options for GY in its current gap.
vector<Option> optionsForY() {
    auto it = gaps.upper_bound(GY);
    --it;
    int l = it->first, r = it->second.r;
    int a, b;  // interior gap (a, b) containing GY, if GY is not a corner
    if (l == -1) {  // left end gap, seats 0..r-1, corner 0 has label r
        if (GY == 0) return {{r, 0, 0}};
        a = 0; b = r;
    } else if (r == Gn) {  // right end gap, corner Gn-1, label Gn-1-l
        if (GY == Gn - 1) return {{Gn - 1 - l, 0, 0}};
        a = l; b = Gn - 1;
    } else {
        a = l; b = r;
    }
    map<pair<int, int>, vector<int>> memo;
    vector<Option> out;
    for (int sig : sigmaSetInt(a, b, GY, memo)) {
        if (sig >= 2) {
            out.push_back({sig, 0, 0});
        } else {
            set<pair<int, int>> pairs;
            sigmaOneRec(a, b, GY, 0, pairs);
            for (auto& pr : pairs) out.push_back({1, pr.first, pr.second});
        }
    }
    return out;
}

// Can GY still be placed exactly at time GX, given `placed` seats are down?
bool feasible(int placed) {
    int rem = GX - placed;  // seats that must go before GY from now
    if (rem < 0) return false;
    int totalRem = Gn - placed;
    for (auto o : optionsForY()) {
        int tot = fw.sumPrefix(o.sig) - fw.sumPrefix(o.sig - 1);
        int greater = totalRem - fw.sumPrefix(o.sig);
        if (greater + o.A <= rem && rem <= greater + tot - 1 - o.D)
            return true;
    }
    return false;
}

// Invoke fn(seat) on every current argmax seat, ascending, excluding GY,
// stopping early when fn returns true. fn may tentatively place/unplace
// seats; failed trials restore the state exactly, and std::set iterators
// stay valid across the inserts/erases a trial performs elsewhere.
template <typename F>
bool forEachArgmaxSeat(F&& fn) {
    if (pq.empty()) return false;
    int best = pq.begin()->score;
    auto it = pq.begin();
    while (it != pq.end() && it->score == best) {
        int l = it->l, r = gaps[l].r;
        ++it;  // advance before any mutation
        for (int s : gapSeats(l, r))
            if (s != GY && fn(s)) return true;
    }
    return false;
}

// Greedy completion: repeatedly take the smallest argmax seat.
void greedyFill(vector<int>& plan) {
    while ((int)plan.size() < Gn) {
        auto& top = *pq.begin();
        int c = gapSeats(top.l, gaps[top.l].r).front();
        placeSeat(c);
        plan.push_back(c);
    }
}

}  // namespace

std::variant<bool, std::vector<int>> recover_plan(int N, int X, int Y) {
    Gn = N; GX = X; GY = Y;
    gaps.clear(); pq.clear();
    memoInt.assign(N + 1, {}); doneInt.assign(N + 1, 0);
    memoEnd.assign(N + 1, {}); doneEnd.assign(N + 1, 0);
    if (N == 1) return std::vector<int>{0};
    std::vector<int> plan;
    if (X == 0) {
        useFw = false;
        placeSeat(Y);
        plan.push_back(Y);
        greedyFill(plan);
        return plan;
    }
    fw.init(N + 2);
    useFw = true;
    for (int i = 0; i < X; i++) {
        bool ok = false;
        auto trySeat = [&](int c) {
            auto removed = placeSeat(c);
            if (feasible(i + 1)) {
                plan.push_back(c);
                ok = true;
                return true;
            }
            unplaceSeat(c, removed);
            return false;
        };
        if (i == 0) {
            for (int c = 0; c < N && !ok; c++)
                if (c != Y) trySeat(c);
        } else {
            forEachArgmaxSeat(trySeat);
        }
        if (!ok) return false;
    }
    // Step X: Y must be an argmax seat now (guaranteed by feasibility).
    useFw = false;
    placeSeat(Y);
    plan.push_back(Y);
    greedyFill(plan);
    return plan;
}
