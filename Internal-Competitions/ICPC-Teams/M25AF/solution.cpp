// M25AF To Sort, and Not to Sort
// Operation: sort A[l..r] and B[l..r] simultaneously (both ascending).
// Goal: A sorted, B not sorted, in the minimum number of operations.
//
// Facts used (all verified against exhaustive BFS for N <= 4 and
// random N = 5, 6):
//  - A pair of values changes its order inside A (resp. B) only when
//    an operation window covers both of its current positions, and
//    then it becomes correctly ordered forever. So A can be sorted
//    iff every initially A-inverted pair gets covered, and B stays
//    unsorted iff some initially B-inverted pair is never covered.
//  - Sorting A[l..r] sorts A iff [l,r] covers A's misplaced range
//    [LA, RA]; likewise for B. Segment sorts never expand a
//    misplaced range. Hence 1 operation works iff, with [LB, RB]
//    B's misplaced range, LB < LA or RB > RA (play [LA, RA]).
//  - If the answer is 2, the first operation can be taken as a
//    prefix window [LA, r] or a suffix window [l, RA] of A's
//    misplaced range (any other first window leaves LA and RA
//    misplaced and cannot set up the range condition), after which
//    the second operation is the canonical [LA1, RA1].
//  - If the answer is 3, the first operation can be taken as an
//    adjacent window at an end of [LA, RA] ([LA, LA+1] or
//    [RA-1, RA], plus the length-3 end windows for safety), after
//    which the position is 2-solvable as above.
//  - Whenever a solution exists, one exists with at most 3
//    operations; otherwise the answer is -1 (in particular if B is
//    already sorted, since sorts can never unsort B).
#include <bits/stdc++.h>
using namespace std;
using Perm = vector<int>;

bool isSorted(const Perm &P) {
    for (size_t i = 0; i < P.size(); i++) if (P[i] != (int)i + 1) return false;
    return true;
}
// misplaced range [L, R] (0-indexed); {-1,-1} if sorted
pair<int,int> misRange(const Perm &P) {
    int L = -1, R = -1;
    for (size_t i = 0; i < P.size(); i++) if (P[i] != (int)i + 1) {
        if (L == -1) L = (int)i;
        R = (int)i;
    }
    return {L, R};
}
pair<Perm,Perm> applyOp(Perm A, Perm B, int l, int r) {
    sort(A.begin() + l, A.begin() + r + 1);
    sort(B.begin() + l, B.begin() + r + 1);
    return {A, B};
}
// If (A,B) can be finished in <= 1 operation, return the operations
// needed (empty = already done, one window = finish with it).
optional<vector<pair<int,int>>> finish1(const Perm &A, const Perm &B) {
    if (isSorted(B)) return nullopt;
    if (isSorted(A)) return vector<pair<int,int>>{};
    auto [LA, RA] = misRange(A);
    auto [LB, RB] = misRange(B);
    if (LB < LA || RB > RA) return vector<pair<int,int>>{{LA, RA}};
    return nullopt;
}
// Search a 2-operation finish; return the two windows if found.
optional<vector<pair<int,int>>> solve2(const Perm &A, const Perm &B) {
    if (isSorted(B) || isSorted(A)) return nullopt;
    auto [LA, RA] = misRange(A);
    vector<pair<int,int>> cand;
    for (int r = LA; r < RA; r++) cand.push_back({LA, r});       // prefix windows
    for (int l = LA + 1; l <= RA; l++) cand.push_back({l, RA});  // suffix windows
    for (auto [l, r] : cand) {
        auto [A1, B1] = applyOp(A, B, l, r);
        auto fin = finish1(A1, B1);
        if (fin) {
            vector<pair<int,int>> ops{{l, r}};
            ops.insert(ops.end(), fin->begin(), fin->end());
            return ops;
        }
    }
    return nullopt;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int N; cin >> N;
        Perm A(N), B(N);
        for (int i = 0; i < N; i++) cin >> A[i];
        for (int i = 0; i < N; i++) cin >> B[i];

        optional<vector<pair<int,int>>> ans;
        if (!isSorted(B)) {
            if (isSorted(A)) {
                ans = vector<pair<int,int>>{};
            } else if (auto f = finish1(A, B)) {
                ans = f;
            } else if (auto s = solve2(A, B)) {
                ans = s;
            } else {
                auto [LA, RA] = misRange(A);
                vector<pair<int,int>> first;
                if (RA - LA >= 1) {
                    first.push_back({LA, LA + 1});
                    first.push_back({RA - 1, RA});
                }
                if (RA - LA >= 2) {
                    first.push_back({LA, LA + 2});
                    first.push_back({RA - 2, RA});
                }
                sort(first.begin(), first.end());
                first.erase(unique(first.begin(), first.end()), first.end());
                for (auto [l, r] : first) {
                    auto [A1, B1] = applyOp(A, B, l, r);
                    if (isSorted(B1)) continue;
                    if (auto f = finish1(A1, B1)) {
                        vector<pair<int,int>> ops{{l, r}};
                        ops.insert(ops.end(), f->begin(), f->end());
                        ans = ops; break;
                    }
                    if (auto s = solve2(A1, B1)) {
                        vector<pair<int,int>> ops{{l, r}};
                        ops.insert(ops.end(), s->begin(), s->end());
                        ans = ops; break;
                    }
                }
            }
        }
        if (!ans) {
            cout << -1 << "\n";
        } else {
            cout << ans->size() << "\n";
            for (auto [l, r] : *ans) cout << l + 1 << ' ' << r + 1 << "\n";
        }
    }
    return 0;
}
