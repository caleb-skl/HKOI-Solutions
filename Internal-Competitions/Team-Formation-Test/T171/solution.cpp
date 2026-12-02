// T171 Optimal Bowing
// Steps are +-1/a_i. Scale by lcm(1..10)=2520 so steps are integers v_i.
// A bowing's loudness is L = 1 / (range of partial sums, including 0),
// because the initial bow position can be chosen optimally for the bowing:
// the walk of partial sums must fit in a window of width W = range, and
// L = 1/W in scaled units. Minimise W, then take the lexicographically
// smallest bowing (d = +, u = -) attaining it.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	vector<int> v(N + 1);
	int maxv = 0;
	for (int i = 1; i <= N; i++) {
		int a; cin >> a;
		v[i] = 2520 / a;
		maxv = max(maxv, v[i]);
	}
	// B_i[r] : starting step i+1 at window position r, steps i+1..N can be
	// completed inside [0, W]. Computed backwards; we only need the final
	// table for the optimal W, so feasibility uses two rows.
	auto feasible = [&](int W) {
		vector<char> nxt(W + 1, 1), cur(W + 1, 0);
		for (int i = N; i >= 1; i--) {
			int s = v[i];
			for (int r = 0; r <= W; r++) {
				char ok = 0;
				if (r + s <= W && nxt[r + s]) ok = 1;
				if (r - s >= 0 && nxt[r - s]) ok = 1;
				cur[r] = ok;
			}
			swap(nxt, cur);
		}
		for (int r = 0; r <= W; r++) if (nxt[r]) return true;
		return false;
	};
	int lo = maxv, hi = 2 * maxv; // greedy centre-seeking shows 2*maxv always works
	while (lo < hi) {
		int mid = lo + (hi - lo) / 2;
		if (feasible(mid)) hi = mid; else lo = mid + 1;
	}
	int W = lo;
	// Full backward table for W.
	vector<vector<char>> B(N + 1, vector<char>(W + 1, 0));
	for (int r = 0; r <= W; r++) B[N][r] = 1;
	for (int i = N - 1; i >= 0; i--) {
		int s = v[i + 1];
		for (int r = 0; r <= W; r++) {
			char ok = 0;
			if (r + s <= W && B[i + 1][r + s]) ok = 1;
			if (r - s >= 0 && B[i + 1][r - s]) ok = 1;
			B[i][r] = ok;
		}
	}
	// Greedy lexicographic construction. O = set of start offsets o still
	// consistent with the chosen prefix; position after i steps is o + S.
	vector<char> O(W + 1, 0);
	for (int r = 0; r <= W; r++) O[r] = B[0][r];
	long long S = 0;
	string out;
	out.reserve(N);
	for (int i = 1; i <= N; i++) {
		bool placed = false;
		for (int t = 0; t < 2 && !placed; t++) {
			long long S2 = (t == 0) ? S + v[i] : S - v[i];
			vector<char> O2(W + 1, 0);
			bool any = false;
			for (int o = 0; o <= W; o++) if (O[o]) {
				long long pos = o + S2;
				if (pos >= 0 && pos <= W && B[i][(size_t)pos]) { O2[o] = 1; any = true; }
			}
			if (any) {
				out.push_back(t == 0 ? 'd' : 'u');
				O.swap(O2);
				S = S2;
				placed = true;
			}
		}
		if (!placed) return 1; // cannot happen for feasible W
	}
	cout << out << "\n";
	return 0;
}
