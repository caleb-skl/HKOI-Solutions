// PL19D - Drawing Circles
// For ground-touching mutually tangent circles, writing
// u = 1/sqrt(radius), a circle fitting between neighbours a
// and b has u = u_a + u_b. Every u is therefore A*u1 + B*u2
// with non-negative integers A, B (componentwise sums, like
// Calkin-Wilf), so gap sizes s = A*u1 + B*u2 can be compared
// EXACTLY: (A - A')/sqrt(r1) vs (B' - B)/sqrt(r2) reduces to
// (A - A')^2 * r2 vs (B' - B)^2 * r1 in 64-bit integers.
// A priority queue holds the current gaps ordered by radius
// (largest first = smallest s), ties broken by the left
// circle's centre x-coordinate (leftmost first).
#include <bits/stdc++.h>
using namespace std;

static long long R1, R2;
// compare A1*u1 + B1*u2 vs A2*u1 + B2*u2 exactly: -1, 0, 1
// The difference is dA*u1 - dB*u2 with dA = A1 - A2,
// dB = B2 - B1. For dA, dB of the same strict sign, compare
// dA*u1 vs dB*u2 by squaring: dA^2 * R2 vs dB^2 * R1.
static int cmpSum(long long A1, long long B1, long long A2, long long B2) {
	long long dA = A1 - A2;
	long long dB = B2 - B1;
	if (dA == 0 && dB == 0) return 0;
	if (dA >= 0 && dB <= 0) return 1;
	if (dA <= 0 && dB >= 0) return -1;
	__int128 left = (__int128)dA * dA * R2;
	__int128 right = (__int128)dB * dB * R1;
	if (left == right) return 0;
	if (dA > 0) return left > right ? 1 : -1;
	return left > right ? -1 : 1;
}

struct Gap {
	int left, right; // circle indices
	long long A, B;  // gap sum coefficients
	double x;        // left circle centre x (tie-break)
};
struct GapCmp {
	bool operator()(const Gap& g1, const Gap& g2) const {
		int c = cmpSum(g1.A, g1.B, g2.A, g2.B);
		if (c != 0) return c > 0; // smaller sum = larger radius = higher priority
		return g1.x > g2.x;       // tie: leftmost first
	}
};

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long r1, r2;
	int N;
	if (!(cin >> r1 >> r2 >> N)) return 0;
	R1 = r1; R2 = r2;
	int maxC = N + 2;
	vector<long long> cA(maxC), cB(maxC);
	vector<double> cu(maxC), cx(maxC);
	double u1 = 1.0 / sqrt((double)r1), u2 = 1.0 / sqrt((double)r2);
	cA[0] = 1; cB[0] = 0; cu[0] = u1; cx[0] = (double)r1;
	cA[1] = 0; cB[1] = 1; cu[1] = u2; cx[1] = (double)r1 + 2.0 * sqrt((double)r1 * (double)r2);
	priority_queue<Gap, vector<Gap>, GapCmp> pq;
	pq.push({0, 1, cA[0] + cA[1], cB[0] + cB[1], cx[0]});
	cout << setprecision(12);
	for (int day = 0; day < N; day++) {
		Gap g = pq.top(); pq.pop();
		int nc = day + 2;
		cA[nc] = cA[g.left] + cA[g.right];
		cB[nc] = cB[g.left] + cB[g.right];
		cu[nc] = cu[g.left] + cu[g.right];
		double rnew = 1.0 / (cu[nc] * cu[nc]);
		cx[nc] = cx[g.left] + 2.0 * sqrt(rnew * (1.0 / (cu[g.left] * cu[g.left])));
		if (day) cout << ' ';
		cout << rnew;
		pq.push({g.left, nc, cA[g.left] + cA[nc], cB[g.left] + cB[nc], cx[g.left]});
		pq.push({nc, g.right, cA[nc] + cA[g.right], cB[nc] + cB[g.right], cx[nc]});
	}
	cout << "\n";
	return 0;
}
