// NP2323 - Double Sequence Expansion
// Expansions F of X and G of Y to a common length correspond to
// monotone lattice paths from (1, 1) to (n, m) with steps
// (1, 0), (0, 1), (1, 1) through the cells (i, j) that the two
// expansions align. One sign direction is feasible iff such a
// path uses only cells with x_i < y_j (resp. x_i > y_j, the same
// test on swapped sequences). By planar duality the path is
// blocked iff the "bad" cells (x_i >= y_j) contain a king chain
// (steps (-1, 0), (0, +1), (-1, +1)) from the far boundary
// (i = n or j = 1) to the near boundary (i = 1 or j = m).
// The chain reachable set is computed column by column: in each
// column it is a union of prefixes of the maximal runs of rows
// with x_i >= y_j, activated by the previous column's set, its
// shift by one row, and the permanent seed row n. Runs are
// located with a segment tree over X (previous/next position
// with value < theta). Identical consecutive thresholds reuse a
// fixed point of the transition.
#include <bits/stdc++.h>
using namespace std;

// Segment tree over A storing minima, for prev/next-less queries.
struct SegMin {
	int n;
	vector<int> t;
	SegMin() {}
	SegMin(const vector<int>& a) { build(a); }
	void build(const vector<int>& a) {
		n = (int)a.size() - 1; // a is 1-indexed, a[0] unused
		t.assign(4 * max(1, n) + 4, INT_MAX);
		if (n) build(1, 1, n, a);
	}
	void build(int v, int l, int r, const vector<int>& a) {
		if (l == r) { t[v] = a[l]; return; }
		int m = (l + r) / 2;
		build(2 * v, l, m, a); build(2 * v + 1, m + 1, r, a);
		t[v] = min(t[2 * v], t[2 * v + 1]);
	}
	// largest p <= i with a[p] < theta, or 0
	int prevLess(int i, int theta) const { return prevLess(1, 1, n, i, theta); }
	int prevLess(int v, int l, int r, int i, int theta) const {
		if (r < 1 || l > i || t[v] >= theta) return 0;
		if (l == r) return l;
		int m = (l + r) / 2;
		int right = prevLess(2 * v + 1, m + 1, r, i, theta);
		if (right) return right;
		return prevLess(2 * v, l, m, i, theta);
	}
	// smallest p >= i with a[p] < theta, or n + 1
	int nextLess(int i, int theta) const { return nextLess(1, 1, n, i, theta); }
	int nextLess(int v, int l, int r, int i, int theta) const {
		if (r < i || l > n || t[v] >= theta) return n + 1;
		if (l == r) return l;
		int m = (l + r) / 2;
		int left = nextLess(2 * v, l, m, i, theta);
		if (left != n + 1) return left;
		return nextLess(2 * v + 1, m + 1, r, i, theta);
	}
};

// True iff a monotone path from (1,1) to (n,m) uses only cells
// with A[i] < B[j]. A = X-side (rows), B = Y-side (columns).
static bool feasibleLess(const vector<int>& A, const vector<int>& B) {
	int n = (int)A.size() - 1, m = (int)B.size() - 1;
	if (n == 0 || m == 0) return true;
	SegMin seg(A);
	using Interval = pair<int, int>; // inclusive [l, r]
	vector<Interval> R; // chain-reachable set in current column
	// Column 1: every bad cell is a seed.
	{
		int theta = B[1];
		int i = 1;
		while (i <= n) {
			if (A[i] >= theta) {
				int runEnd = seg.nextLess(i, theta) - 1;
				R.push_back({i, runEnd});
				i = runEnd + 1;
			} else i++;
		}
	}
	auto containsOne = [&]() {
		return !R.empty() && R.front().first == 1;
	};
	if (containsOne()) return false;
	int j = 2;
	while (j <= m) {
		int theta = B[j];
		// Fixed point: same theta as previous column and R stable
		// -> skip the whole run of this theta.
		if (theta == B[j - 1]) {
			// Check stability by computing one step below; if the
			// step changes R we continue normally from there.
		}
		// Build S = R ∪ (R - 1) ∪ {n}, merged.
		vector<Interval> S;
		S.reserve(2 * R.size() + 1);
		for (auto& in : R) {
			S.push_back(in);
			if (in.first > 1) S.push_back({in.first - 1, in.second - 1});
			else if (in.second > 1) S.push_back({1, in.second - 1});
		}
		S.push_back({n, n});
		sort(S.begin(), S.end());
		vector<Interval> Sm;
		for (auto& in : S) {
			if (!Sm.empty() && in.first <= Sm.back().second + 1)
				Sm.back().second = max(Sm.back().second, in.second);
			else Sm.push_back(in);
		}
		// Activate runs of {A >= theta} meeting S.
		vector<Interval> R2;
		for (auto& in : Sm) {
			int a = in.first, b = in.second;
			int pos = a;
			while (pos <= b) {
				int runL, runR;
				if (A[pos] >= theta) {
					runL = seg.prevLess(pos, theta) + 1;
					runR = seg.nextLess(pos, theta) - 1;
				} else {
					int nl = seg.nextLess(pos, theta); // first < theta at/after pos; run starts after it
					if (nl > b) break;
					pos = nl + 1;
					if (pos > b) break;
					if (A[pos] < theta) { pos++; continue; }
					runL = pos;
					runR = seg.nextLess(pos, theta) - 1;
				}
				int entry = min(runR, b);
				if (!R2.empty() && R2.back().first == runL)
					R2.back().second = max(R2.back().second, entry);
				else R2.push_back({runL, entry});
				pos = runR + 1;
			}
		}
		bool stable = (R2 == R);
		R.swap(R2);
		if (containsOne()) return false;
		if (stable && theta == B[j - 1]) {
			// Skip ahead over the constant-theta run.
			int j2 = j;
			while (j2 + 1 <= m && B[j2 + 1] == theta) j2++;
			if (j2 == m) return R.empty();
			j = j2 + 1;
			continue;
		}
		j++;
	}
	return R.empty();
}

static bool solveInstance(const vector<int>& X, const vector<int>& Y) {
	return feasibleLess(X, Y) || feasibleLess(Y, X);
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!freopen("expand.in", "r", stdin)) return 0;
	freopen("expand.out", "w", stdout);
	int c, n, m, q;
	if (!(cin >> c >> n >> m >> q)) return 0;
	vector<int> X(n + 1), Y(m + 1);
	for (int i = 1; i <= n; i++) cin >> X[i];
	for (int j = 1; j <= m; j++) cin >> Y[j];
	string ans;
	ans.push_back(solveInstance(X, Y) ? '1' : '0');
	for (int iq = 0; iq < q; iq++) {
		int kx, ky;
		cin >> kx >> ky;
		vector<pair<int, int>> chx(kx), chy(ky);
		for (auto& p : chx) cin >> p.first >> p.second;
		for (auto& p : chy) cin >> p.first >> p.second;
		vector<int> X2 = X, Y2 = Y;
		for (auto& p : chx) X2[p.first] = p.second;
		for (auto& p : chy) Y2[p.first] = p.second;
		ans.push_back(solveInstance(X2, Y2) ? '1' : '0');
	}
	cout << ans << "\n";
	return 0;
}
