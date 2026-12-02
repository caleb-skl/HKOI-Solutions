// S093 Posters
// Rule 2 (each new poster's left edge is at or right of every earlier
// poster's right edge, or its top edge is at or below that poster's
// bottom edge) already implies rule 1's non-overlap. For poster i let
// L = H - H_i. A placement with left edge x is feasible iff
// y = max{bottom_j : right_j > x} (0 if none) satisfies y <= L.
// The minimal feasible x is max{right_j : bottom_j > L} (0 if none),
// since any smaller x inherits a bottom above L, and at that x every
// poster with right edge > x has bottom <= L. One pass per poster.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	long long H;
	if (!(cin >> N >> H)) return 0;
	vector<long long> right_, bottom_;
	right_.reserve(N);
	bottom_.reserve(N);
	for (int i = 0; i < N; i++) {
		long long Wi, Hi;
		cin >> Wi >> Hi;
		long long L = H - Hi;
		long long x = 0;
		for (size_t j = 0; j < right_.size(); j++)
			if (bottom_[j] > L) x = max(x, right_[j]);
		long long y = 0;
		for (size_t j = 0; j < right_.size(); j++)
			if (right_[j] > x) y = max(y, bottom_[j]);
		cout << x << ' ' << y << "\n";
		right_.push_back(x + Wi);
		bottom_.push_back(y + Hi);
	}
	return 0;
}
