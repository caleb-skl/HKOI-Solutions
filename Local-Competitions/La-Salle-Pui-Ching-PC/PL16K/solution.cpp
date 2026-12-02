// PL16K Lattice Points
// Answer = F((R+D)^2) - F((R-D)^2 - 1) where
// F(S) = #{(x, y) : x^2 + y^2 <= S}, the second term
// omitted when R < D. F by summing over x with integer
// square roots; (R+D) <= 1e6 so at most 1e6 iterations.
#include <bits/stdc++.h>
using namespace std;
using int64 = long long;
int64 isqrt64(int64 s) {
	int64 r = sqrt((long double)s);
	while ((r + 1) * (r + 1) <= s) r++;
	while (r * r > s) r--;
	return r;
}
int64 countLE(int64 S) {
	if (S < 0) return 0;
	int64 X = isqrt64(S);
	int64 total = 0;
	for (int64 x = 0; x <= X; x++) {
		int64 ymax = isqrt64(S - x * x);
		int64 col = 2 * ymax + 1;
		total += (x == 0) ? col : 2 * col;
	}
	return total;
}
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int64 R, D;
	if (!(cin >> R >> D)) return 0;
	int64 hi = (R + D) * (R + D);
	int64 ans = countLE(hi);
	if (R >= D) {
		int64 lo = (R - D) * (R - D);
		ans -= countLE(lo - 1);
	}
	cout << ans << "\n";
	return 0;
}
