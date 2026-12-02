#include <bits/stdc++.h>
using namespace std;

// PL25K Keep Sorting. Permutation of length 3N; one operation
// sorts a subarray of length at most 2N. Minimum operations:
// 0 if sorted; 1 iff the misplaced positions span at most 2N;
// 2 iff one of the explicit two-operation constructions below
// applies; otherwise 3 via [1,2N], [N+1,3N], [1,2N] (after the
// first two sorts the last third holds {2N+1..3N} and the
// first two thirds hold {1..2N} as a multiset, so the third
// sort finishes). Blocks: X = [1..N], Y = [N+1..2N],
// Z = [2N+1..3N]; "S-values" are 1..N, "L-values" 2N+1..3N.
//   C2: no L-value in X            -> [N+1,3N], [1,2N]
//   R : with p = first wrong position in X, k = min(p, N):
//       no value >= k + 2N in X    -> [N+1,3N], [k,k+2N-1]
//   L : with q = last wrong position in Z (q <= 3N-1),
//       k = max(1, q-2N+1): no value <= k-1 in Z
//                                  -> [1,2N], [k,k+2N-1]
//   M : with k = min(p, N): the rightmost S-value sits at
//       position <= k + 2N - 1     -> [k,k+2N-1], [N+1,3N]
//   M': some k with max(1, q-2N+1) <= k <= min(l_min, N),
//       l_min = leftmost L-value position
//                                  -> [k,k+2N-1], [1,2N]
// The characterisation was verified against exhaustive BFS
// for N = 2 and thousands of random permutations for N = 3, 4.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N;
    if (!(cin >> N)) return 0;
    long long n3 = 3 * N;
    vector<long long> A(n3 + 2);
    for (long long i = 1; i <= n3; i++) cin >> A[i];
    vector<long long> pos(n3 + 2);
    for (long long i = 1; i <= n3; i++) pos[A[i]] = i;

    long long mn = n3 + 1, mx = 0;
    for (long long i = 1; i <= n3; i++)
        if (A[i] != i) { mn = min(mn, i); mx = max(mx, i); }
    vector<pair<long long, long long>> ops;
    if (mx == 0) {
        cout << 0 << "\n";
        return 0;
    }
    if (mx - mn + 1 <= 2 * N) {
        cout << 1 << "\n" << mn << ' ' << mx << "\n";
        return 0;
    }
    long long p = N + 1;
    for (long long i = 1; i <= N; i++) if (A[i] != i) { p = i; break; }
    long long q = 2 * N;
    for (long long i = n3; i >= 2 * N + 1; i--) if (A[i] != i) { q = i; break; }
    long long maxX = 0, minZ = n3 + 1;
    for (long long i = 1; i <= N; i++) maxX = max(maxX, A[i]);
    for (long long i = 2 * N + 1; i <= n3; i++) minZ = min(minZ, A[i]);
    long long s_max = 0, l_min = n3 + 1;
    for (long long v = 1; v <= N; v++) s_max = max(s_max, pos[v]);
    for (long long v = 2 * N + 1; v <= n3; v++) l_min = min(l_min, pos[v]);

    if (l_min >= N + 1) {  // C2
        ops = {{N + 1, n3}, {1, 2 * N}};
    } else if (long long k = min(p, N); maxX < k + 2 * N) {  // R
        ops = {{N + 1, n3}, {k, k + 2 * N - 1}};
    } else if (q <= n3 - 1) {  // L
        long long k = max(1LL, q - 2 * N + 1);
        if (minZ >= k) ops = {{1, 2 * N}, {k, k + 2 * N - 1}};
    }
    if (ops.empty()) {  // M
        long long k = min(p, N);
        if (s_max <= k + 2 * N - 1) ops = {{k, k + 2 * N - 1}, {N + 1, n3}};
    }
    if (ops.empty()) {  // M'
        long long klo = max(1LL, q - 2 * N + 1), khi = min(l_min, N);
        if (klo <= khi) ops = {{klo, klo + 2 * N - 1}, {1, 2 * N}};
    }
    if (ops.empty()) {  // 3 operations always suffice
        ops = {{1, 2 * N}, {N + 1, n3}, {1, 2 * N}};
    }
    cout << ops.size() << "\n";
    for (auto &pr : ops) cout << pr.first << ' ' << pr.second << "\n";
    return 0;
}
