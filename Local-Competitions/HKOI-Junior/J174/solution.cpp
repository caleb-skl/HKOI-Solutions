// J174 Crosses: count axis-parallel squares (bottom-left (x, y),
// side L >= 1, inside the N x M grid) whose two diagonals together
// contain all K given points. A point (a, b) is on the main
// diagonal iff a - b = x - y and x <= a <= x + L; on the
// anti-diagonal iff a + b = x + y + L and x <= a <= x + L.
// Cases: all points on a main diagonal (shared d = a - b), all on
// an anti-diagonal (shared s = a + b), and mixed cases where d and
// s' = x + y + L are pinned by the points and L = s' + d - 2x makes
// the feasible x an interval. K = 0 counts all squares in closed
// form; K = 1 subtracts the squares centred on the point, which
// both diagonal cases count.
#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	i64 N, M;
	int K;
	if (!(cin >> N >> M >> K)) return 0;
	vector<i64> A(K), B(K);
	for (int i = 0; i < K; i++) cin >> A[i] >> B[i];
	if (K == 0) {
		i64 t = min(N, M);
		__int128 ans = (__int128)t * N * M - (__int128)(N + M) * t * (t - 1) / 2 + (__int128)(t - 1) * t * (2 * t - 1) / 6;
		cout << (i64)ans << "\n";
		return 0;
	}
	i64 amin = *min_element(A.begin(), A.end());
	i64 amax = *max_element(A.begin(), A.end());
	i64 total = 0;
	// all points on a main diagonal: a - b all equal
	{
		i64 d = A[0] - B[0];
		bool ok = true;
		for (int i = 0; i < K; i++) if (A[i] - B[i] != d) ok = false;
		if (ok) {
			for (i64 x = max(0LL, d); x <= amin; x++) {
				i64 lo = max(1LL, amax - x);
				i64 hi = min(N - x, M - x + d);
				if (hi >= lo) total += hi - lo + 1;
			}
		}
	}
	// all points on an anti-diagonal: a + b all equal
	{
		i64 s = A[0] + B[0];
		bool ok = true;
		for (int i = 0; i < K; i++) if (A[i] + B[i] != s) ok = false;
		if (ok) {
			for (i64 x = max(0LL, s - M); x <= amin; x++) {
				i64 lo = max(1LL, amax - x);
				i64 hi = min(N - x, s - x);
				if (hi >= lo) total += hi - lo + 1;
			}
		}
	}
	if (K == 1) {
		// subtract squares centred at the point (counted twice)
		i64 c = min(min(A[0], B[0]), min(N - A[0], M - B[0]));
		total -= c;
		cout << total << "\n";
		return 0;
	}
	// mixed cases: point 0 on the main diagonal, or on the anti
	set<pair<i64, i64>> cand;
	{
		i64 d = A[0] - B[0];
		i64 sp = 0;
		bool has = false, ok = true;
		for (int i = 0; i < K; i++) if (A[i] - B[i] != d) {
			i64 si = A[i] + B[i];
			if (!has) { sp = si; has = true; }
			else if (si != sp) ok = false;
		}
		if (ok && has) cand.insert({d, sp});
	}
	{
		i64 sp = A[0] + B[0];
		i64 d = 0;
		bool has = false, ok = true;
		for (int i = 0; i < K; i++) if (A[i] + B[i] != sp) {
			i64 di = A[i] - B[i];
			if (!has) { d = di; has = true; }
			else if (di != d) ok = false;
		}
		if (ok && has) cand.insert({d, sp});
	}
	for (auto& pr : cand) {
		i64 d = pr.first, sp = pr.second;
		bool ok = true, offMain = false, offAnti = false;
		for (int i = 0; i < K; i++) {
			if (A[i] - B[i] != d && A[i] + B[i] != sp) ok = false;
			if (A[i] - B[i] != d) offMain = true;
			if (A[i] + B[i] != sp) offAnti = true;
		}
		// skip squares already counted by a pure case (all points on
		// one diagonal); a genuine mixed square has points off both
		if (!ok || !offMain || !offAnti) continue;
		// L = sp + d - 2x >= 1; y = x - d
		i64 hiL = (sp + d - 1 >= 0) ? (sp + d - 1) / 2 : -1;
		i64 lo = max({0LL, d, sp + d - N, sp - M});
		i64 hi = min({amin, sp + d - amax, hiL});
		if (hi >= lo) total += hi - lo + 1;
	}
	cout << total << "\n";
	return 0;
}
