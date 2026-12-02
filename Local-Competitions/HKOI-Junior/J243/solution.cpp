// J243 Neat Corridor: press parities x_1..x_M (M = N-K+1) determine
// the final string. With w0_j = S_j xor S_{j-1}, neatness (a single
// 0->1 transition at position tau) is equivalent to
// x_j xor x_{j-K} = w0_j xor [j == tau]. Per residue class mod K the
// x's form a chain fixed by prefix XORs; every class except
// r0 = M mod K carries one consistency condition C_r = xor of w0 over
// the class. Feasible iff at most one class r != r0 has C_r = 1; tau
// must lie in that class (or in r0 / be absent when all C_r = 0).
// Choosing tau flips the suffix of its class chain from tau onward;
// pick the flip minimising the total number of presses.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, K;
	if (!(cin >> N >> K)) return 0;
	string Ss;
	cin >> Ss;
	vector<int> S(N + 2, 0), w0(N + 2, 0);
	for (int j = 1; j <= N; j++) S[j] = Ss[j - 1] - '0';
	for (int j = 1; j <= N; j++) w0[j] = S[j] ^ S[j - 1];
	int M = N - K + 1;
	int r0 = M % K;
	vector<int> C(K, 0);
	for (int j = 1; j <= N; j++) C[j % K] ^= w0[j];
	int rho = -1, zcount = 0;
	for (int r = 0; r < K; r++) if (r != r0 && C[r]) { zcount++; rho = r; }
	if (zcount >= 2) { cout << -1 << "\n"; return 0; }
	bool tauMandatory = (zcount == 1);
	if (!tauMandatory) rho = r0;
	vector<int> x(M + 2, 0);
	long long total = 0;
	// classes are residue classes of j mod K; chain indices j = first, first+K, ...
	for (int r = 0; r < K; r++) {
		int first = (r == 0 ? K : r); // smallest j >= 1 with j % K == r
		if (first > N && first > M) continue;
		// chain values under w0 for unknown positions j <= M
		vector<int> js;
		for (int j = first; j <= M; j += K) js.push_back(j);
		vector<int> xv(js.size(), 0);
		int pre = 0;
		// prefix XOR along ALL equations of the class up to each unknown:
		// equations are at j = first, first+K, ...; unknown at position j
		// gets xor of w0 over equations <= j.
		size_t idx = 0;
		for (int j = first; j <= N; j += K) {
			pre ^= w0[j];
			if (j <= M) { xv[idx++] = pre; }
		}
		if (r != rho) {
			for (size_t i = 0; i < js.size(); i++) { x[js[i]] = xv[i]; total += xv[i]; }
		} else {
			// try flips at every equation index tau of this class, and
			// (if allowed) no flip. Flip at tau toggles xv for js >= tau.
			long long base = 0;
			for (int v : xv) base += v;
			long long best = tauMandatory ? (long long)4e18 : base;
			int bestTau = -1;
			// suffix gain of flipping from each unknown position
			long long suffixDelta = 0;
			// iterate tau candidates in decreasing order over unknowns,
			// plus tau in the tail (no effect, delta 0) when mandatory.
			if (tauMandatory) best = base; // tail tau: delta 0
			for (int i = (int)js.size() - 1; i >= 0; i--) {
				suffixDelta += (xv[i] == 0 ? 1 : -1);
				if (base + suffixDelta < best) { best = base + suffixDelta; bestTau = js[i]; }
			}
			for (size_t i = 0; i < js.size(); i++) {
				int v = xv[i];
				if (bestTau != -1 && js[i] >= bestTau) v ^= 1;
				x[js[i]] = v;
				total += v;
			}
		}
	}
	cout << total << "\n";
	bool firstOut = true;
	for (int j = 1; j <= M; j++) if (x[j]) {
		if (!firstOut) cout << ' ';
		cout << j;
		firstOut = false;
	}
	if (total > 0) cout << "\n";
	return 0;
}
