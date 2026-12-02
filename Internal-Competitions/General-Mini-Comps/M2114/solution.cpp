// M2114 Harmonious Music (variant B — the "Alex" version)
//
// Given A_1..A_N, you may increment any element by 1 at cost 1 per
// increment (increments only). Make the multiset of values exactly
// {L, L+1, ..., L+N-1} for some integer L, minimising the total cost.
//
// Sort A ascending. For a fixed L, feasibility requires every target
// L+i to be assigned to an element <= L+i, and by the standard exchange
// argument the cheapest assignment matches the sorted A to the sorted
// targets in order: if two elements were assigned to targets out of
// order, swapping their targets never increases the cost and never
// breaks feasibility (targets only grow). So feasibility for L is
// exactly A_(i) <= L + i for all i (0-based), i.e. L >= L0 where
// L0 = max_i (A_(i) - i).
//
// For any feasible L the cost is the same whichever order-preserving
// matching is used:
//   sum_i (L + i - A_(i)) = N*L + N*(N-1)/2 - sum(A),
// which is strictly increasing in L (N >= 1). Hence the optimum is the
// smallest feasible start, L = L0. O(N log N), int64 throughout.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    if (!(cin >> N)) return 0;
    vector<long long> A(N);
    long long sum = 0;
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
        sum += A[i];
    }
    sort(A.begin(), A.end());

    long long L0 = LLONG_MIN;
    for (int i = 0; i < N; ++i) L0 = max(L0, A[i] - i);

    long long cost = (long long)N * L0 + (long long)N * (N - 1) / 2 - sum;
    cout << cost << '\n';
    return 0;
}
