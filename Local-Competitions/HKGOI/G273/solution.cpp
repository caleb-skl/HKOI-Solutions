// G273 Light Rail Rides
// Let o be the balance offset relative to the initial balance B
// (o = 0 at the start; o += R_i - C_i after ride i). Before ride
// i the balance B + o must be > 0, i.e. B >= 1 - o; after paying
// (before the rebate) it must satisfy B + o - C_i >= -50, i.e.
// B >= C_i - 50 - o. The minimum feasible B is the maximum of
// these bounds over all rides.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	long long o = 0, B = 0;
	for (int i = 0; i < N; i++) {
		long long C, R;
		cin >> C >> R;
		B = max(B, 1 - o);
		B = max(B, C - 50 - o);
		o += R - C;
	}
	cout << B << "\n";
	return 0;
}
