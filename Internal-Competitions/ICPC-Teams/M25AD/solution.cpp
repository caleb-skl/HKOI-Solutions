// M25AD What's the Time, Mr. Fox?
// Player i is caught iff A_i * U < L and (A_i * U) / P > L / W,
// i.e. with s = L / U and rho = W / P > 1: s/rho < A_i < s.
// For a window whose largest element is A_m, the best s is just
// above A_m, catching #{i <= m : A_i * W > A_m * P} players.
// The gaps of A are non-increasing, so when m grows by 1 the lower
// threshold A_m / rho grows across an interval of length
// (A_{m+1} - A_m) / rho < A_{m+1} - A_m, which contains at most one
// A_i (two would form a gap smaller than the gap at position m,
// contradicting concavity). Hence the catch count is non-decreasing
// in m and the optimum takes m = N:
//   answer = N - #{i : A_i * W <= A_N * P}   (one binary search)
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, Q;
    long long L;
    if (!(cin >> N >> L >> Q)) return 0;
    vector<long long> A(N);
    for (int i = 0; i < N; i++) cin >> A[i];
    long long AN = A.back();
    while (Q--) {
        long long P, W;
        cin >> P >> W;
        // count i with A_i * W <= A_N * P
        __int128 rhs = (__int128)AN * P;
        int lo = 0, hi = N;
        while (lo < hi) {
            int mid = lo + (hi - lo + 1) / 2;
            if ((__int128)A[mid - 1] * W <= rhs) lo = mid;
            else hi = mid - 1;
        }
        cout << (N - lo) << "\n";
    }
    return 0;
}
