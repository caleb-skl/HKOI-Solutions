// J034 Bridge: the bridge joins one point on the first bank
// (first two input points) to one on the second bank (last
// two), so the shortest bridge is the minimum Euclidean
// distance over the four cross-bank pairs. Printed correct to
// 3 decimal places.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	double x[4], y[4];
	for (int i = 0; i < 4; i++) if (!(cin >> x[i] >> y[i])) return 0;
	double best = 1e100;
	for (int i = 0; i < 2; i++)
		for (int j = 2; j < 4; j++)
			best = min(best, hypot(x[i] - x[j], y[i] - y[j]));
	cout.setf(ios::fixed);
	cout << setprecision(3) << best << "\n";
	return 0;
}
