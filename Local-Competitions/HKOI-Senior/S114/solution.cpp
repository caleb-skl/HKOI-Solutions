// S114 Circular Circuit
// Stability of position i constrains its two neighbours:
// |a_{i-1} - a_{i+1}| <= C. So the even positions and the odd
// positions each form a cyclic sequence whose adjacent values differ
// by at most C (for odd N the step-2 walk is a single cycle through
// all positions). A sorted group w has such a cycle iff every gap
// w[i+1]-w[i] <= C and every 2-step gap w[i+1]-w[i-1] <= C (for
// size >= 3; size 2 needs |w1-w0| <= C, size 1 is trivial), realised
// by the zigzag w0, w2, w4, ..., then odd indices descending.
// For even N the two groups must be the contiguous sorted halves:
// a gap or 2-step gap inside a half would force the two cycles to
// cross a cut at least 4 times in total, but at most 2 edges can
// cross it. (Verified against brute force on random small cases.)
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// check a sorted group and produce its zigzag cycle; false if impossible
bool groupCycle(const vector<ll> &w, ll C, vector<ll> &out) {
	int k = (int)w.size();
	out.clear();
	if (k == 0) return true;
	if (k == 1) { out = w; return true; }
	if (k == 2) {
		if (llabs(w[1] - w[0]) > C) return false;
		out = w;
		return true;
	}
	for (int i = 0; i + 1 < k; i++) if (w[i + 1] - w[i] > C) return false;
	for (int i = 1; i + 1 < k; i++) if (w[i + 1] - w[i - 1] > C) return false;
	for (int i = 0; i < k; i += 2) out.push_back(w[i]);
	for (int i = (k % 2 == 0 ? k - 1 : k - 2); i >= 1; i -= 2) out.push_back(w[i]);
	return true;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	ll C;
	if (!(cin >> N >> C)) return 0;
	vector<ll> v(N);
	for (auto &x : v) cin >> x;
	if (C < 0) { cout << -1 << "\n"; return 0; }
	if (N <= 2) {
		for (int i = 0; i < N; i++) { if (i) cout << ' '; cout << v[i]; }
		cout << "\n";
		return 0;
	}
	sort(v.begin(), v.end());
	vector<ll> ans(N);
	if (N % 2 == 1) {
		vector<ll> cyc;
		if (!groupCycle(v, C, cyc)) { cout << -1 << "\n"; return 0; }
		for (int j = 0; j < N; j++) ans[(2 * j) % N] = cyc[j];
	} else {
		vector<ll> lo(v.begin(), v.begin() + N / 2), hi(v.begin() + N / 2, v.end());
		vector<ll> cycE, cycO;
		if (!groupCycle(lo, C, cycE) || !groupCycle(hi, C, cycO)) { cout << -1 << "\n"; return 0; }
		for (int j = 0; j < N / 2; j++) { ans[2 * j] = cycE[j]; ans[2 * j + 1] = cycO[j]; }
	}
	for (int i = 0; i < N; i++) { if (i) cout << ' '; cout << ans[i]; }
	cout << "\n";
	return 0;
}
