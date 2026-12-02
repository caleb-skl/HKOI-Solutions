// J191 Alice and Wings: W_i = (B + iA) mod M for i = 1, 2, 3 with
// 0 <= A, B < M; find a solution with minimal M. Any solution has
// M > max(W_i), so writing A = (W2 - W1) + e1 M = (W3 - W2) + e2 M,
// the wrap counts are forced: e_i = 0 when W_{i+1} - W_i >= 0 and 1
// otherwise (the differences are smaller than M in absolute value).
// With D = (W2 - W1) - (W3 - W2) we need (e2 - e1) M = D. If D = 0,
// M = max(W_i) + 1 works and is minimal. If D != 0 then M = |D| is
// forced, feasible iff it exceeds max(W_i) and the sign condition
// holds. Then B = (W1 - A) mod M.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long W1, W2, W3;
	if (!(cin >> W1 >> W2 >> W3)) return 0;
	long long mx = max({W1, W2, W3});
	long long d1 = W2 - W1, d2 = W3 - W2;
	long long D = d1 - d2;
	long long e1 = d1 < 0 ? 1 : 0, e2 = d2 < 0 ? 1 : 0;
	long long M;
	if (D == 0) {
		M = mx + 1;
	} else {
		M = llabs(D);
		if (M <= mx || (e2 - e1) * M != D) {
			cout << "No solution\n";
			return 0;
		}
	}
	long long A = d1 + e1 * M;
	long long B = ((W1 - A) % M + M) % M;
	cout << A << ' ' << B << ' ' << M << "\n";
	return 0;
}
