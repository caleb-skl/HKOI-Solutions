// PL16B Salt Trading
// Splitting 100 into x, y, z for the three routes, every
// trader must return strictly more than 100, i.e.
// x > 100/a, y > 100/b, z > 100/c. Such a split exists iff
// the sum of the three strict lower bounds is below 100:
// 100 * (1/a + 1/b + 1/c) < 100, i.e. 1/a + 1/b + 1/c < 1
// (any slack can be padded into any route, and a zero amount
// would return 0, so all three bounds really are needed).
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long double a, b, c;
	if (!(cin >> a >> b >> c)) return 0;
	long double s = 1.0L / a + 1.0L / b + 1.0L / c;
	cout << (s < 1.0L - 1e-18L ? "Yes" : "No") << "\n";
	return 0;
}
