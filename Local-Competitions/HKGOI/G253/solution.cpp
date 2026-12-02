// G253 Navigation
// Moves change one coordinate at a time, so the axes are
// independent. For one axis with displacement m >= 0 and step
// sizes 1 and K, write m = qK + r (0 <= r < K). Using t net
// long steps costs |t| + |m - tK| (the remaining distance is
// closed with single steps in one direction), which decreases
// up to t = q and increases from t = q + 1 on, so the optimum
// is min(q + r, q + 1 + (K - r)) - go straight, or overshoot
// once and come back. Emit the moves for x, then for y.
#include <bits/stdc++.h>
using namespace std;
static void axis(long long d, long long K, char bigPos, char smlPos,
                 char bigNeg, char smlNeg, string &out) {
	if (d == 0) return;
	long long m = d > 0 ? d : -d;
	char big = d > 0 ? bigPos : bigNeg;
	char sml = d > 0 ? smlPos : smlNeg;
	char smlBack = d > 0 ? smlNeg : smlPos;
	long long q = m / K, r = m % K;
	if (r == 0 || q + r <= q + 1 + (K - r)) {
		out.append((size_t)q, big);
		out.append((size_t)r, sml);
	} else {
		out.append((size_t)(q + 1), big);
		out.append((size_t)(K - r), smlBack);
	}
}
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long X1, Y1, K, X2, Y2;
	if (!(cin >> X1)) return 0;
	cin >> Y1 >> K >> X2 >> Y2;
	string out;
	axis(X2 - X1, K, 'E', 'e', 'W', 'w', out);
	axis(Y2 - Y1, K, 'N', 'n', 'S', 's', out);
	cout << out << "\n";
	return 0;
}
