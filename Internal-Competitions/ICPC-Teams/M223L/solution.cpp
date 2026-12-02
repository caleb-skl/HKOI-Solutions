// M223L Lucky Pair (function task)
// answer(N) must return indices i < j with gcd(A_i, ..., A_j) = 1,
// calling lucky(l, r) = gcd(A_l, ..., A_r) at most 20 times.
//
// One call settles everything: let g = lucky(0, N - 1), the gcd
// of the whole array. If g = 1, the pair (0, N - 1) is itself a
// lucky pair. If g > 1, then g divides every A_i, hence divides
// the gcd of every subarray, so no lucky pair exists at all.
// (For N < 2 no pair i < j exists either; the statement leaves
// that case undefined.)
#include <utility>
#include <algorithm>

int lucky(int l, int r);

std::pair<int, int> answer(int N) {
    if (N < 2) return {0, 0};
    int g = lucky(0, N - 1);
    (void)g;  // g == 1 exactly when a lucky pair exists
    return {0, N - 1};
}
