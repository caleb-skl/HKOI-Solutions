// T173 Secret Meeting
// Person i is at (x_i + t*u_i, y_i + t*v_i) on day t. Travel cost to a
// meeting point (X, Y) is max(C*|dx|, D*|dy|) (Nonapus card). For each
// query (C, D): over days t in [1, T] and integer (X, Y), minimise the
// maximum cost; output the earliest optimal day and the cost.
//
// For fixed t the problem separates: min over (X,Y) of
// max_i max(C|a_i - X|, D|b_i - Y|) = max(C*rangeX(t)/2, D*rangeY(t)/2),
// because max_i max(A_i, B_i) = max(max_i A_i, max_i B_i) and X, Y are
// independent; all a_i, b_i are even, so the ranges are even and the
// halving is exact. rangeX(t) = max_i (x_i + t u_i) - min_i (x_i + t u_i)
// is convex piecewise linear in t (likewise rangeY); with |u_i| <= 2000
// there are <= 4001 distinct slopes, so both ranges are tabulated for
// all t in [1, T] by walking the line envelopes. Per query,
// g(t) = max(C*rangeX(t), D*rangeY(t)) is discrete-convex, and a binary
// search on g(t+1) - g(t) finds the leftmost minimiser.
#include <bits/stdc++.h>
using namespace std;
using i128 = __int128_t;

struct Line { long long m, b; }; // y = m t + b

// Envelope (max or min) of lines grouped by slope; returns for each
// integer t in [0, T] the envelope value, walking breakpoints in order.
// Lines must be given with distinct slopes sorted ascending; for the max
// envelope `mx` is true.
vector<long long> tabulate(vector<Line> lines, long long T, bool mx) {
	sort(lines.begin(), lines.end(), [](const Line &a, const Line &b) { return a.m < b.m; });
	// hull with breakpoints as fractions num/den (den > 0): line k becomes
	// active for t >= bp[k] (bp[0] = -inf).
	vector<Line> hull;
	vector<long long> bpNum, bpDen; // per hull line, activation threshold
	for (auto &ln : lines) {
		while (!hull.empty()) {
			Line l1 = hull.back();
			// intersection of l1 and ln: t* = (l1.b - ln.b) / (ln.m - l1.m)
			long long num = l1.b - ln.b;
			long long den = ln.m - l1.m; // > 0 (slopes distinct, ascending)
			if (hull.size() >= 2) {
				// if t*(prev, l1) >= t*(l1, ln), l1 is unnecessary
				long long pn = bpNum.back(), pd = bpDen.back();
				// compare pn/pd >= num/den  <=>  pn*den >= num*pd (pd, den > 0)
				if ((i128)pn * den >= (i128)num * pd) {
					hull.pop_back(); bpNum.pop_back(); bpDen.pop_back();
					continue;
				}
			}
			hull.push_back(ln);
			bpNum.push_back(num); bpDen.push_back(den);
			break;
		}
		if (hull.empty()) {
			hull.push_back(ln);
			bpNum.push_back(LLONG_MIN / 4); bpDen.push_back(1);
		}
	}
	// NOTE: for the min envelope we negate all lines, take max, negate back.
	vector<long long> out(T + 1);
	size_t idx = 0;
	for (long long t = 0; t <= T; t++) {
		while (idx + 1 < hull.size()) {
			// advance if t >= bp[idx+1]
			if ((i128)t * bpDen[idx + 1] >= bpNum[idx + 1]) idx++;
			else break;
		}
		out[t] = hull[idx].m * t + hull[idx].b;
	}
	return out;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	long long T;
	if (!(cin >> N >> T)) return 0;
	vector<long long> x(N), y(N), u(N), v(N);
	for (int i = 0; i < N; i++) cin >> x[i] >> y[i] >> u[i] >> v[i];
	// group lines by slope: for max keep max intercept, for min keep min
	map<long long, long long> bestMaxX, bestMinX, bestMaxY, bestMinY;
	for (int i = 0; i < N; i++) {
		auto ins = [](map<long long, long long> &mp, long long slope, long long val, bool mx) {
			auto it = mp.find(slope);
			if (it == mp.end()) mp[slope] = val;
			else it->second = mx ? max(it->second, val) : min(it->second, val);
		};
		ins(bestMaxX, u[i], x[i], true);
		ins(bestMinX, u[i], x[i], false);
		ins(bestMaxY, v[i], y[i], true);
		ins(bestMinY, v[i], y[i], false);
	}
	auto toLines = [](const map<long long, long long> &mp, bool negate) {
		vector<Line> ls;
		for (auto &kv : mp) ls.push_back({negate ? -kv.first : kv.first, negate ? -kv.second : kv.second});
		return ls;
	};
	vector<long long> U = tabulate(toLines(bestMaxX, false), T, true);
	vector<long long> Lneg = tabulate(toLines(bestMinX, true), T, true); // max of -(min lines) = -min
	vector<long long> V = tabulate(toLines(bestMaxY, false), T, true);
	vector<long long> Wneg = tabulate(toLines(bestMinY, true), T, true);
	vector<long long> rangeX(T + 1), rangeY(T + 1);
	for (long long t = 0; t <= T; t++) {
		rangeX[t] = U[t] + Lneg[t]; // U - min = U + (-min)
		rangeY[t] = V[t] + Wneg[t];
	}
	int Q;
	cin >> Q;
	for (int i = 0; i < Q; i++) {
		long long C, D;
		cin >> C >> D;
		auto g = [&](long long t) -> i128 {
			i128 a = (i128)C * rangeX[t];
			i128 b = (i128)D * rangeY[t];
			return a > b ? a : b;
		};
		long long lo = 1, hi = T;
		while (lo < hi) {
			long long mid = lo + (hi - lo) / 2;
			if (g(mid + 1) < g(mid)) lo = mid + 1;
			else hi = mid;
		}
		i128 ans = g(lo) / 2;
		long long ansLL = (long long)ans;
		cout << lo << ' ' << ansLL << "\n";
	}
	return 0;
}
