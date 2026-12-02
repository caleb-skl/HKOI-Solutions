// PL19J - Just A $10 Note
// Answer: ceil(7N/2) coins, achieved by carrying N coins
// of $5, floor(3N/2) coins of $2 (for odd N: (3N-1)/2),
// and N coins of $1 (for odd N: N+1). See README.md for
// how this was established: the binding cases are the
// single-amount demand vectors (LP duality: for any coin
// weights w >= 0 the adversary's best response puts all N
// customers on one change amount), the per-amount
// feasibility has an exact interval characterisation, and
// the resulting table was verified exhaustively for
// N <= 7 against every demand vector, exactly for every
// two-amount vector for all N <= 50, and against random
// demand vectors for larger N.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long N;
	if (!(cin >> N)) return 0;
	cout << (7 * N + 1) / 2 << "\n"; // ceil(7N/2)
	return 0;
}
