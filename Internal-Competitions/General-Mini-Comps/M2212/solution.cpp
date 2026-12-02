// M2212 Sort, Not Swap
//
// Sort the grader's array (distinct values) with two operations:
// not_swap(i, j) swaps A[i], A[j] (a transposition, counted as S), and
// shift(i, j, k) cycles the values A[i] -> A[j] -> A[k] -> A[i] (a
// 3-cycle, counted as T). Goal: minimise S, and keep T <= N/2.
//
// A 3-cycle is an even permutation and a transposition is odd, so with
// mu(i) = the sorted position of the element now at i, S = 0 is
// possible iff mu is even, i.e. iff the number of even-length cycles
// of mu is even; otherwise exactly one not_swap is necessary and
// sufficient. The construction works cycle by cycle:
//
// - Odd cycle (c_0 -> c_1 -> ... -> c_{L-1} -> c_0): the shifts
//   shift(c_0, c_1, c_2), shift(c_0, c_3, c_4), ... each fix two more
//   entries, resolving the cycle with (L-1)/2 shifts.
// - Even cycle, when the single not_swap is spent on it:
//   not_swap(c_0, c_1) fixes c_1 and leaves an odd cycle
//   (c_0 -> c_2 -> ... -> c_{L-1} -> c_0), resolved with (L-2)/2
//   shifts.
// - Two even cycles A, B paired: shift(a_0, a_1, b_0) fixes a_1 and
//   merges the rest into one odd cycle
//   (a_0 -> b_1 -> ... -> b_{L2-1} -> b_0 -> a_2 -> ... -> a_0),
//   resolved with (L1+L2-2)/2 further shifts, (L1+L2)/2 in total.
//
// Summing over all cycles gives T <= N/2 (equality only when every
// cycle is even and no not_swap is used), with S = 0 or 1 as forced by
// parity. Runs in O(N log N) time (one sort) and O(N) extra memory.
#include <bits/stdc++.h>
using namespace std;

// Provided by the grader.
void not_swap(int i, int j);
void shift(int i, int j, int k);

namespace {

// Resolve an odd-length movement cycle cyc (mu(cyc[t]) = cyc[t+1],
// indices mod L) using only shifts: (L-1)/2 of them.
void resolve_odd(const vector<int>& cyc) {
    int L = (int)cyc.size();
    for (int t = 1; t + 1 < L; t += 2) shift(cyc[0], cyc[t], cyc[t + 1]);
}

// Resolve an even-length cycle using the single not_swap plus
// (L-2)/2 shifts.
void resolve_even_with_swap(const vector<int>& cyc) {
    int L = (int)cyc.size();
    not_swap(cyc[0], cyc[1]);
    if (L > 2) {
        vector<int> rem;
        rem.reserve(L - 1);
        rem.push_back(cyc[0]);
        for (int t = 2; t < L; t++) rem.push_back(cyc[t]);
        resolve_odd(rem);
    }
}

// Resolve two even-length cycles together using only shifts:
// (L1+L2)/2 of them.
void resolve_even_pair(const vector<int>& A, const vector<int>& B) {
    shift(A[0], A[1], B[0]);
    vector<int> merged;
    merged.reserve(A.size() + B.size() - 1);
    merged.push_back(A[0]);
    for (size_t t = 1; t < B.size(); t++) merged.push_back(B[t]);
    merged.push_back(B[0]);
    for (size_t t = 2; t < A.size(); t++) merged.push_back(A[t]);
    resolve_odd(merged);
}

}  // namespace

void answer(int N, vector<int> A) {
    if (N <= 1) return;
    // home[value] = index of value in sorted order.
    vector<int> sortedA = A;
    sort(sortedA.begin(), sortedA.end());
    unordered_map<int, int> home;
    home.reserve(N * 2);
    for (int i = 0; i < N; i++) home[sortedA[i]] = i;
    vector<int> mu(N);
    for (int i = 0; i < N; i++) mu[i] = home[A[i]];

    // Cycle decomposition of mu.
    vector<char> seen(N, 0);
    vector<vector<int>> oddCycles, evenCycles;
    for (int i = 0; i < N; i++) {
        if (seen[i] || mu[i] == i) { seen[i] = 1; continue; }
        vector<int> cyc;
        int v = i;
        while (!seen[v]) {
            seen[v] = 1;
            cyc.push_back(v);
            v = mu[v];
        }
        if (cyc.size() % 2 == 1) oddCycles.push_back(move(cyc));
        else evenCycles.push_back(move(cyc));
    }

    // mu is odd iff the number of even-length cycles is odd; spend the
    // one not_swap on the first even cycle in that case.
    size_t firstPair = 0;
    if (evenCycles.size() % 2 == 1) {
        resolve_even_with_swap(evenCycles[0]);
        firstPair = 1;
    }
    for (size_t e = firstPair; e + 1 < evenCycles.size(); e += 2)
        resolve_even_pair(evenCycles[e], evenCycles[e + 1]);
    for (const auto& cyc : oddCycles) resolve_odd(cyc);
}
