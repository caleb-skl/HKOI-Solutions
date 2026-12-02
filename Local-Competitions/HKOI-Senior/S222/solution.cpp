// S222 Gathering
// Key derivation (verified against direct simulation): although the invited
// friends walk one by one in index order, the total number of shouts equals
// a sum over unordered invited pairs of a cost that depends only on the two
// positions and the destination x: for positions a <= b,
//   cost(a, b, x) = (b - a) + dist(x, [a, b]) = max(x, b) - min(x, a).
// (During the earlier walker's walk the other is at home; during the later
// walker's walk the other is already at x; the two contributions always add
// to this.) Hence the problem is: choose K friends and x minimising the sum
// of pair costs. For fixed x the pair cost is separable in this form, and an
// exchange argument (verified by brute force on small cases) shows an
// optimal invited set is contiguous in position-sorted order. So: sort the
// positions, slide a window of K consecutive friends, and for each window
// minimise over x. The x-dependent part,
//   Extra(x) = sum_t (K-1-t) * max(p_t - x, 0) + t * max(x - p_t, 0)
// (t = rank inside the window), is convex piecewise linear in x with
// breakpoints at the window positions, so its minimum is at a window
// position found by binary search on the slope. All window sums are O(log N)
// with prefix sums.
#include <bits/stdc++.h>
using namespace std;
using i128 = __int128_t;

string toString(i128 v) {
	if (v == 0) return "0";
	bool neg = v < 0;
	if (neg) v = -v;
	string s;
	while (v > 0) { s.push_back('0' + (int)(v % 10)); v /= 10; }
	if (neg) s.push_back('-');
	reverse(s.begin(), s.end());
	return s;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long L;
	int N, K;
	if (!(cin >> L >> N >> K)) return 0;
	vector<long long> p(N);
	for (int i = 0; i < N; i++) cin >> p[i];
	sort(p.begin(), p.end());
	if (K <= 1) { cout << 0 << "\n"; return 0; }
	// Prefix sums: S1 = sum p_j, S2 = sum j * p_j (j = global index).
	vector<i128> S1(N + 1, 0), S2(N + 1, 0);
	for (int i = 0; i < N; i++) {
		S1[i + 1] = S1[i] + (i128)p[i];
		S2[i + 1] = S2[i] + (i128)i * p[i];
	}
	auto sumIdx = [&](long long a, long long b) -> i128 { // sum of j for j in [a, b)
		if (b <= a) return 0;
		return (i128)(b - 1 + a) * (b - a) / 2;
	};
	// Extra(x) for the window starting at l, positions p[l..l+K-1].
	auto extra = [&](int l, long long x) -> i128 {
		int r = l + K; // exclusive
		// first index >= x and first index > x within [l, r)
		int lo = lower_bound(p.begin() + l, p.begin() + r, x) - p.begin();
		int hi = upper_bound(p.begin() + l, p.begin() + r, x) - p.begin();
		i128 res = 0;
		// t with p_t > x: weight (K-1-(t-l)) = (K-1+l-t), term (p_t - x)
		{
			i128 cnt = r - hi;
			if (cnt > 0) {
				i128 sumP = S1[r] - S1[hi];
				i128 sumJP = S2[r] - S2[hi];
				i128 sumJ = sumIdx(hi, r);
				// sum (K-1+l-j) * p_j = (K-1+l) sumP - sumJP
				res += ((i128)(K - 1 + l) * sumP - sumJP) - (i128)x * ((i128)(K - 1 + l) * cnt - sumJ);
			}
		}
		// t with p_t < x: weight (t-l), term (x - p_t)
		{
			i128 cnt = lo - l;
			if (cnt > 0) {
				i128 sumP = S1[lo] - S1[l];
				i128 sumJP = S2[lo] - S2[l];
				i128 sumJ = sumIdx(l, lo);
				// sum (j-l)(x - p_j) = x (sumJ - l cnt) - (sumJP - l sumP)
				res += (i128)x * (sumJ - (i128)l * cnt) - (sumJP - (i128)l * sumP);
			}
		}
		return res;
	};
	// Slope of Extra just right of position value x (within window l):
	// -sum_{p_t > x} (K-1-(t-l)) + sum_{p_t < x} (t-l). Nondecreasing in x.
	auto slopeRight = [&](int l, long long x) -> i128 {
		int r = l + K;
		int lo = lower_bound(p.begin() + l, p.begin() + r, x) - p.begin();
		int hi = upper_bound(p.begin() + l, p.begin() + r, x) - p.begin();
		i128 cntL = lo - l;
		i128 sumJL = sumIdx(l, lo);
		i128 left = sumJL - (i128)l * cntL;
		i128 cntR = r - hi;
		i128 sumJR = sumIdx(hi, r);
		i128 right = (i128)(K - 1 + l) * cntR - sumJR;
		return left - right;
	};

	i128 best = -1;
	for (int l = 0; l + K <= N; l++) {
		int r = l + K;
		i128 sumP = S1[r] - S1[l];
		i128 sumJP = S2[r] - S2[l];
		// Base = sum_j p_j * (2(j-l) - K + 1) = 2 sumJP - (2l + K - 1) sumP
		i128 base = 2 * sumJP - (i128)(2 * l + K - 1) * sumP;
		// Binary search smallest m in [l, r) with slopeRight(p[m]) >= 0.
		int loI = l, hiI = r - 1, m0 = r - 1;
		while (loI <= hiI) {
			int mid = loI + (hiI - loI) / 2;
			if (slopeRight(l, p[mid]) >= 0) { m0 = mid; hiI = mid - 1; }
			else loI = mid + 1;
		}
		i128 bestExtra = -1;
		for (int m = max(l, m0 - 1); m <= min(r - 1, m0 + 1); m++) {
			i128 e = extra(l, p[m]);
			if (bestExtra < 0 || e < bestExtra) bestExtra = e;
		}
		i128 total = base + bestExtra;
		if (best < 0 || total < best) best = total;
	}
	cout << toString(best) << "\n";
	return 0;
}
