// G261 Sushi Go
// Prices: white $10, red $12, black $27, noodles $33, ice cream
// $18. A tea set (one white + one noodles) costs $40 and is sold
// from 14:00 to 16:59 inclusive; each set replaces $43 of
// separate items, so in the window take s = min(A1, A4) sets.
// Ice cream: paying for p cups yields p + (p / X) * Y cups (the
// buy-X-get-Y-free promotion, repeated; inactive when Y = 0);
// the cheapest sufficient p is found by binary search since the
// yield is nondecreasing in p. Red and black have no promotions.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long A[6];
	for (int i = 1; i <= 5; i++) if (!(cin >> A[i])) return 0;
	long long H, M, X, Y;
	cin >> H >> M >> X >> Y;
	long long cost = 12 * A[2] + 27 * A[3];
	long long minutes = H * 60 + M;
	bool tea = (minutes >= 14 * 60 && minutes <= 16 * 60 + 59);
	long long s = tea ? min(A[1], A[4]) : 0;
	cost += 40 * s + 10 * (A[1] - s) + 33 * (A[4] - s);
	long long p;
	if (Y == 0) {
		p = A[5];
	} else {
		long long lo = 0, hi = A[5]; // hi always suffices (free >= 0)
		while (lo < hi) {
			long long mid = (lo + hi) / 2;
			if (mid + (mid / X) * Y >= A[5]) hi = mid;
			else lo = mid + 1;
		}
		p = lo;
	}
	cost += 18 * p;
	cout << cost << "\n";
	return 0;
}
