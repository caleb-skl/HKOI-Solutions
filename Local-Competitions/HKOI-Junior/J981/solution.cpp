// J981 Simultaneous Equations: solve ax + by = c,
// dx + ey = f over the integers (coefficients in [-2000, 2000]).
// Non-zero determinant: unique solution by Cramer's rule
// (the statement guarantees it is integral). Zero determinant:
// if both equations are 0 = const, answer by the constants;
// otherwise the system is consistent (infinitely many
// solutions) iff the triples (a, b, c) and (d, e, f) are
// proportional, tested by the remaining 2x2 minors.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long a, b, c, d, e, f;
	if (!(cin >> a >> b >> c >> d >> e >> f)) return 0;
	long long det = a * e - b * d;
	if (det != 0) {
		long long x = (c * e - b * f) / det;
		long long y = (a * f - c * d) / det;
		cout << x << ' ' << y << "\n";
		return 0;
	}
	if (a == 0 && b == 0 && d == 0 && e == 0) {
		cout << (c == 0 && f == 0 ? "many solutions\n" : "no solution\n");
		return 0;
	}
	if (a * f == c * d && b * f == c * e) cout << "many solutions\n";
	else cout << "no solution\n";
	return 0;
}
