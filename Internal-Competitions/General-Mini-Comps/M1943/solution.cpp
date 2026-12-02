#include "food.h"

#include <algorithm>
#include <climits>
#include <random>
#include <unordered_set>
#include <utility>
#include <vector>

using namespace std;

namespace {

// ---------------------------------------------------------------------------
// State
//
// A dish is in exactly one of three states:
//   good    - it appeared in a meal whose customer was NOT poisoned, so it is
//             certainly not bad;
//   bad     - certainly bad: some poisoned meal's clause shrank to this dish
//             alone (see below);
//   suspect - everything else; the true bad dishes are among the suspects
//             plus the certainly bad ones.
//
// Every poisoned meal whose dishes are not already explained by a certainly
// bad dish leaves a CLAUSE: the set of suspect dishes in that meal, at least
// one of which must be bad.  Clauses only ever shrink (when a dish is proved
// good) and disappear (when a dish in them is proved bad).  A clause of size
// 1 proves its dish bad, which may satisfy further clauses.
//
// Predictions on meals that are not already decided by a certainly bad or a
// certainly good dish are made by majority vote over a POOL of candidate
// bad-sets: sets of one fixed size k (the smallest size for which the
// sampler can find any) that are consistent with everything learnt so far.
// The pool is filtered exactly after every response, and rebuilt from
// scratch only when it runs completely empty.
// ---------------------------------------------------------------------------

int n = 0;                          // number of dishes
vector<char> isGood;                // certified good
vector<char> isBad;                 // certainly bad
vector<int> badList;                // the certainly bad dishes
vector<vector<int>> clauses;        // active clauses (sorted dish lists)

vector<vector<int>> pool;           // candidate bad-sets, each sorted, size poolK
int poolK = -1;                     // candidate size; -1 = no pool built yet
int ladderFloor = 1;                // smallest size the sampler ever succeeded
                                    // at; the true smallest feasible size is
                                    // non-decreasing over time (the consistent
                                    // family only shrinks), so never retry
                                    // smaller sizes

vector<int> markArr;                // timestamped membership marks
int markCur = 1;

mt19937 rng(20261129u);             // fixed seed: deterministic behaviour

const int POOL_TARGET = 400;        // candidates to aim for when rebuilding

void markStamp(const vector<int>& dishes) {
    if (++markCur == INT_MAX) {
        fill(markArr.begin(), markArr.end(), 0);
        markCur = 1;
    }
    for (int d : dishes) markArr[d] = markCur;
}

void propagateSingletons();         // forward declaration

void markBad(int d) {
    if (isBad[d]) return;
    isBad[d] = 1;
    badList.push_back(d);
    // Every clause containing d is satisfied now.
    clauses.erase(remove_if(clauses.begin(), clauses.end(),
                            [&](const vector<int>& c) {
                                return binary_search(c.begin(), c.end(), d);
                            }),
                  clauses.end());
}

void markGood(int d) {
    if (isGood[d] || isBad[d]) return;
    isGood[d] = 1;
    for (auto& c : clauses) {
        auto it = lower_bound(c.begin(), c.end(), d);
        if (it != c.end() && *it == d) c.erase(it);
    }
    // A clause may have shrunk to a single dish.  (It can never become
    // empty: the truly bad dish inside it is never in a clean meal.)
    propagateSingletons();
}

void propagateSingletons() {
    for (;;) {
        int single = -1;
        for (const auto& c : clauses)
            if (c.size() == 1) { single = c[0]; break; }
        if (single < 0) return;
        markBad(single);
    }
}

// ---------------------------------------------------------------------------
// Candidate generation.  A PoolBuilder samples hitting sets of the active
// clauses: sets of `need` suspect dishes meeting every clause.  Three
// randomised methods, cheapest first:
//   greedySample    - repeatedly add a random dish of a random unhit clause;
//   overshootSample - greedy with extra dishes, then prune redundant ones;
//   walksatSample   - local search: swap dishes in/out to fix unhit clauses.
// ---------------------------------------------------------------------------

struct PoolBuilder {
    const vector<vector<int>>& dishClauses;   // dish -> clauses containing it
    const vector<int>& suspects;
    int need = 0;

    vector<int> hitCnt;                       // per clause: chosen dishes in it
    vector<int> unhitList;                    // clauses with hitCnt == 0
    vector<int> unhitPos;                     // index into unhitList, or -1
    vector<char> inChosen;
    vector<int> chosen;

    void resetState() {
        hitCnt.assign(clauses.size(), 0);
        unhitList.clear();
        unhitPos.assign(clauses.size(), -1);
        for (int i = 0; i < (int)clauses.size(); ++i) {
            unhitPos[i] = (int)unhitList.size();
            unhitList.push_back(i);
        }
        inChosen.assign(n, 0);
        chosen.clear();
    }

    void applyAdd(int d) {
        inChosen[d] = 1;
        chosen.push_back(d);
        for (int c : dishClauses[d])
            if (++hitCnt[c] == 1) {
                int p = unhitPos[c];
                int last = unhitList.back();
                unhitList[p] = last;
                unhitPos[last] = p;
                unhitList.pop_back();
                unhitPos[c] = -1;
            }
    }

    void applyRemove(int d) {
        inChosen[d] = 0;
        for (size_t i = 0; i < chosen.size(); ++i)
            if (chosen[i] == d) {
                chosen[i] = chosen.back();
                chosen.pop_back();
                break;
            }
        for (int c : dishClauses[d])
            if (--hitCnt[c] == 0) {
                unhitPos[c] = (int)unhitList.size();
                unhitList.push_back(c);
            }
    }

    // Add random dishes from random unhit clauses until all clauses are hit
    // or `limit` dishes have been used.
    bool greedyRun(int limit) {
        while (!unhitList.empty()) {
            if ((int)chosen.size() >= limit) return false;
            int c = unhitList[rng() % unhitList.size()];
            const vector<int>& ds = clauses[c];
            applyAdd(ds[rng() % ds.size()]);
        }
        return true;
    }

    bool greedySample() {
        resetState();
        return greedyRun(need);
    }

    bool overshootSample() {
        resetState();
        if (!greedyRun(need + 4)) return false;
        // Prune: drop any dish whose clauses are all hit by other dishes.
        vector<int> order = chosen;
        shuffle(order.begin(), order.end(), rng);
        for (int d : order) {
            if ((int)chosen.size() <= need) break;
            bool redundant = true;
            for (int c : dishClauses[d])
                if (hitCnt[c] < 2) { redundant = false; break; }
            if (redundant) applyRemove(d);
        }
        return (int)chosen.size() <= need;
    }

    bool walksatSample() {
        resetState();
        if (need == 0) return unhitList.empty();
        if ((int)suspects.size() < need) return false;
        vector<int> perm = suspects;
        shuffle(perm.begin(), perm.end(), rng);
        for (int i = 0; i < need; ++i) applyAdd(perm[i]);
        int best = (int)unhitList.size(), stall = 0;
        for (int it = 0; it < 1500 && !unhitList.empty(); ++it) {
            int c = unhitList[rng() % unhitList.size()];
            const vector<int>& ds = clauses[c];
            // Swap in a random dish of this unhit clause (none of its
            // dishes is currently chosen) for a random chosen dish.
            int dIn = ds[rng() % ds.size()];
            int dOut = chosen[rng() % chosen.size()];
            applyRemove(dOut);
            applyAdd(dIn);
            int u = (int)unhitList.size();
            if (u < best) { best = u; stall = 0; }
            else if (++stall > 300) return false;
        }
        return unhitList.empty();
    }
};

// Turn a sampled hitting set (size <= need) into a full candidate of size
// exactly need + |badList| by padding with arbitrary suspects; insert it
// into `out` if it is new.  Returns true iff it was new.
bool addCandidate(const vector<int>& extra0, int need,
                  const vector<int>& suspects,
                  unordered_set<unsigned long long>& seen,
                  vector<vector<int>>& out) {
    vector<int> extra = extra0;
    if ((int)extra.size() < need) {
        vector<int> shuffled = suspects;
        shuffle(shuffled.begin(), shuffled.end(), rng);
        vector<char> used(n, 0);
        for (int d : extra) used[d] = 1;
        for (int d : shuffled) {
            if ((int)extra.size() >= need) break;
            if (!used[d]) { extra.push_back(d); used[d] = 1; }
        }
        if ((int)extra.size() < need) return false;
    }
    vector<int> cand = badList;
    cand.insert(cand.end(), extra.begin(), extra.end());
    sort(cand.begin(), cand.end());
    unsigned long long key = 0;
    for (int d : cand) key = key * 512 + (unsigned long long)(d + 1);
    if (!seen.insert(key).second) return false;
    out.push_back(move(cand));
    return true;
}

// Try to collect candidates whose non-bad part has size `need`.
// Returns the number collected (0 = none found at this size).
int buildPoolAtSize(int need, const vector<vector<int>>& dishClauses,
                    const vector<int>& suspects, vector<vector<int>>& out) {
    out.clear();
    if (need < 0) return 0;
    PoolBuilder b{dishClauses, suspects};
    b.need = need;
    unordered_set<unsigned long long> seen;

    // Phase 1: plain greedy - up to 40 attempts to find a first candidate.
    int method = -1;                          // 0 greedy, 1 overshoot, 2 walksat
    for (int a = 0; a < 40 && method < 0; ++a)
        if (b.greedySample() &&
            addCandidate(b.chosen, need, suspects, seen, out))
            method = 0;
    // Phase 2: overshoot and prune.
    for (int a = 0; a < 40 && method < 0; ++a)
        if (b.overshootSample() &&
            addCandidate(b.chosen, need, suspects, seen, out))
            method = 1;
    // Phase 3: WalkSAT-style local search.
    for (int a = 0; a < 15 && method < 0; ++a)
        if (b.walksatSample() &&
            addCandidate(b.chosen, need, suspects, seen, out))
            method = 2;
    if (method < 0) return 0;

    // Collect more candidates with the method that worked.  WalkSAT samples
    // are expensive, so settle for a smaller pool from them.
    const int target = (method == 2) ? 150 : POOL_TARGET;
    const int stallLimit = (method == 2) ? 60 : 300;
    int sinceNew = 0;
    while ((int)out.size() < target && sinceNew < stallLimit) {
        bool ok = (method == 0) ? b.greedySample()
                  : (method == 1) ? b.overshootSample()
                                  : b.walksatSample();
        if (ok && addCandidate(b.chosen, need, suspects, seen, out))
            sinceNew = 0;
        else
            ++sinceNew;
    }
    return (int)out.size();
}

// Rebuild the pool from scratch at the smallest feasible candidate size.
void rebuildPool() {
    pool.clear();
    poolK = -1;
    vector<vector<int>> dishClauses(n);
    for (int i = 0; i < (int)clauses.size(); ++i)
        for (int d : clauses[i]) dishClauses[d].push_back(i);
    vector<int> suspects;
    for (int d = 0; d < n; ++d)
        if (!isGood[d] && !isBad[d]) suspects.push_back(d);
    const int kMin = max({1, (int)badList.size(), ladderFloor});
    for (int k = kMin; k <= 5; ++k) {
        vector<vector<int>> cand;
        if (buildPoolAtSize(k - (int)badList.size(), dishClauses, suspects,
                            cand) > 0) {
            pool = move(cand);
            poolK = k;
            ladderFloor = k;
            return;
        }
    }
    // The sampler found nothing at any size (should not happen: the true
    // bad-set is always consistent).  Fall back to a single crude candidate
    // so that voting can continue; it will be filtered and rebuilt later.
    vector<int> cand = badList;
    for (int d : suspects) {
        if ((int)cand.size() >= 5) break;
        cand.push_back(d);
    }
    if (cand.empty() && n > 0) cand.push_back(0);
    sort(cand.begin(), cand.end());
    poolK = (int)cand.size();
    pool.push_back(move(cand));
}

void ensurePool() {
    if (poolK < 0 || pool.empty()) rebuildPool();
}

// Drop candidates invalidated by the latest response.
//   clean meal: a candidate may not use any dish of the meal (now good).
//   poisoned meal with a new clause: a candidate must hit that clause.
// Either way a candidate must contain every certainly bad dish.
void filterPool(const vector<int>* newClause, const vector<int>& meal,
                bool cleanMeal) {
    if (poolK < 0 || pool.empty()) return;
    if (cleanMeal) markStamp(meal);
    else if (newClause) markStamp(*newClause);
    else return;                        // poisoned but explained: nothing new
    vector<vector<int>> kept;
    kept.reserve(pool.size());
    for (auto& cand : pool) {
        bool ok = true;
        if (cleanMeal) {
            for (int d : cand)
                if (markArr[d] == markCur) { ok = false; break; }
        } else {
            bool hit = false;
            for (int d : cand)
                if (markArr[d] == markCur) { hit = true; break; }
            ok = hit;
        }
        if (ok)
            for (int b : badList)
                if (!binary_search(cand.begin(), cand.end(), b)) {
                    ok = false;
                    break;
                }
        if (ok) kept.push_back(cand);
    }
    pool.swap(kept);
}

bool predictByVote(const vector<int>& meal) {
    markStamp(meal);
    int cnt = 0;
    for (const auto& cand : pool) {
        for (int d : cand)
            if (markArr[d] == markCur) { ++cnt; break; }
    }
    return 2 * cnt > (int)pool.size();
}

} // namespace

void initialize(int N) {
    n = N;
    isGood.assign(n, 0);
    isBad.assign(n, 0);
    badList.clear();
    clauses.clear();
    pool.clear();
    poolK = -1;
    ladderFloor = 1;
    markArr.assign(n, 0);
    markCur = 1;
}

void customerLeaves(bool hadEaten[]) {
    vector<int> meal;
    meal.reserve(n);
    bool hasBad = false, hasSuspect = false;
    for (int i = 0; i < n; ++i) {
        if (!hadEaten[i]) continue;
        meal.push_back(i);
        if (isBad[i]) hasBad = true;
        else if (!isGood[i]) hasSuspect = true;
    }

    bool prediction;
    if (hasBad) {
        prediction = true;              // certain: a bad dish was eaten
    } else if (!hasSuspect) {
        prediction = false;             // certain: everything eaten is good
    } else {
        ensurePool();
        prediction = pool.empty() ? true : predictByVote(meal);
    }

    guess(prediction);
    bool truth = getResponse();

    if (!truth) {
        // Clean meal: every dish in it is certified good.
        for (int d : meal) markGood(d);
        filterPool(nullptr, meal, true);
    } else {
        // Poisoned meal: build the clause of its unexplained suspect dishes.
        vector<int> cl;
        bool explained = false;
        for (int d : meal) {
            if (isBad[d]) explained = true;
            else if (!isGood[d]) cl.push_back(d);
        }
        if (!explained) {
            clauses.push_back(cl);
            propagateSingletons();
            filterPool(&cl, meal, false);
        }
    }
}
