// J183 Shortest Path: moves of size 1 or a multiple of K on an
// N x M board. The two axes are independent; each is a 1D problem on
// a line of length L from s to e. For s < e write d = e - s =
// qK + r. Candidate constructions (each verified by simulation
// before use): a single jump when r = 0 or d = 1; the undershoot
// qK followed by r ones (always feasible); all ones; and the
// overshoot family (q + 1)K with K - r ones back, arranged as
// jump-then-ones, ones-split-around-one-jump, or two jumps around
// the ones. The shortest verified candidate wins; the reverse
// direction is handled by solving the swapped problem and
// reversing/negating the moves.
#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

// signed moves for s <= e on [1, L]
vector<i64> solveForward(i64 L, i64 s, i64 e, i64 K) {
	i64 d = e - s;
	if (d == 0) return {};
	i64 q = d / K, r = d % K;
	vector<vector<i64>> cands;
	auto verify = [&](const vector<i64>& mv) {
		i64 pos = s;
		for (i64 m : mv) {
			if (m == 0) return false;
			i64 sz = llabs(m);
			if (!(sz == 1 || sz % K == 0)) return false;
			pos += m;
			if (pos < 1 || pos > L) return false;
		}
		return pos == e;
	};
	if (r == 0 || d == 1) cands.push_back({d});
	if (q >= 1 && r >= 1) {
		vector<i64> mv{q * K};
		for (i64 i = 0; i < r; i++) mv.push_back(1);
		cands.push_back(mv);
	}
	if (d <= 2000) cands.push_back(vector<i64>((size_t)d, 1));
	if (r >= 1) {
		i64 J = (q + 1) * K, back = K - r;
		// ones split around a single jump of size J
		if (back <= (s - 1) + (L - e)) {
			i64 b0 = max(0LL, back - (L - e));
			vector<i64> mv;
			for (i64 i = 0; i < b0; i++) mv.push_back(-1);
			mv.push_back(J);
			for (i64 i = 0; i < back - b0; i++) mv.push_back(-1);
			cands.push_back(mv);
		}
		// two jumps A and J - A around the backward ones (with some
		// ones allowed before the first jump)
		i64 lo = max(K, back + 1 - s);
		i64 hi = min(J - K, L - 1);
		for (i64 A : {((lo + K - 1) / K) * K, (hi / K) * K}) {
			if (A < lo || A > hi || A <= 0 || A >= J) continue;
			i64 b0 = min(back, max(0LL, A - (L - s)));
			vector<i64> mv;
			for (i64 i = 0; i < b0; i++) mv.push_back(-1);
			mv.push_back(A);
			for (i64 i = 0; i < back - b0; i++) mv.push_back(-1);
			mv.push_back(J - A);
			cands.push_back(mv);
		}
	}
	vector<i64> best;
	bool have = false;
	for (auto& c : cands) {
		if (!verify(c)) continue;
		if (!have || c.size() < best.size()) { best = c; have = true; }
	}
	if (!have) { // fallback: all ones (only reachable when d < K)
		return vector<i64>((size_t)d, 1);
	}
	return best;
}

vector<i64> solve1D(i64 L, i64 s, i64 e, i64 K) {
	if (s <= e) return solveForward(L, s, e, K);
	auto mv = solveForward(L, e, s, K);
	reverse(mv.begin(), mv.end());
	for (auto& m : mv) m = -m;
	return mv;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	i64 N, M, K;
	if (!(cin >> N >> M >> K)) return 0;
	i64 Sr, Sc, Er, Ec;
	cin >> Sr >> Sc;
	cin >> Er >> Ec;
	auto rows = solve1D(N, Sr, Er, K);
	auto cols = solve1D(M, Sc, Ec, K);
	cout << rows.size() + cols.size() << "\n";
	for (i64 m : rows) cout << (m > 0 ? "down " : "up ") << llabs(m) << "\n";
	for (i64 m : cols) cout << (m > 0 ? "right " : "left ") << llabs(m) << "\n";
	return 0;
}
