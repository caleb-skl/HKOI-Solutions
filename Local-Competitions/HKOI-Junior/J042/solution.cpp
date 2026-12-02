// J042 Currency Exchange: the day's rate r means 1 unit of A
// buys r units of B (A->B multiplies by r, B->A divides by r,
// per the statement's worked example). Conversions are free
// and all-in is never worse, so track the best achievable
// holdings in each currency day by day:
//   A' = max(A, B / r),  B' = max(B, A * r).
// Start holding M of A; the answer is the final A, rounded to
// 2 decimal places.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	long double M;
	if (!(cin >> N >> M)) return 0;
	long double A = M, B = 0;
	for (int i = 0; i < N; i++) {
		long double r;
		cin >> r;
		long double nA = max(A, B / r);
		long double nB = max(B, A * r);
		A = nA;
		B = nB;
	}
	cout.setf(ios::fixed);
	cout << setprecision(2) << (double)A << "\n";
	return 0;
}
