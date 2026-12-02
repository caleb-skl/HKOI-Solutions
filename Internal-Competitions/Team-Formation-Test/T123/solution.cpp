// T123 Telepathy Card Game
// The friend's play order is fixed; only the order of my cards is chosen.
// The two half cards (halve if even, unchanged if odd) split the game
// into three phases. If my half is played on my turn p and the friend's
// half is his card h_f, then the friend's phase sums F0,F1,F2 and my
// per-phase card quotas c0,c1 are determined by p. With my phase sums
// m0,m1 (and m2 = M - m0 - m1) the final pool is
//   h(h(F0 + m0) + F1 + m1) + F2 + m2,  h(v) = v/2 if v even else v.
// Writing s01 = m0 + m1, K = F0 + F1 and loss = (F0 + m0) - h(F0 + m0)
// (0 if F0 + m0 is odd, else (F0 + m0)/2), the value equals
//   F2 + M + phi, where
//   phi = K - loss                    if K + s01 - loss is odd,
//   phi = (K - loss - s01) / 2        if K + s01 - loss is even.
// So per p only extremal achievable (m0, s01) pairs matter, and those are
// obtained from three min-plus DPs over my cards indexed by
// (c0, c1, m0 mod 4, s01 mod 2): minimum m0, minimum 3*m0 + 2*m1 (whose
// value gives loss + s01 = (F0 + W)/2 in the even case), and minimum s01.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int N;
	if (!(cin >> N)) return 0;
	vector<long long> fr(N), me(N);
	for (int i = 0; i < N; i++) cin >> fr[i];
	for (int i = 0; i < N; i++) cin >> me[i];

	int hf = -1; // friend's half position, 0-based
	for (int i = 0; i < N; i++) if (fr[i] == -2) hf = i;
	vector<long long> frPref(N + 1, 0);
	for (int i = 0; i < N; i++) frPref[i + 1] = frPref[i] + (fr[i] == -2 ? 0 : fr[i]);

	vector<long long> cards; // my increase cards
	for (int i = 0; i < N; i++) if (me[i] != -2) cards.push_back(me[i]);
	long long M = 0;
	for (auto v : cards) M += v;
	int C = (int)cards.size(); // N - 1

	const int INF = 2e9;
	// dp[c0][c1][r4][r2] = {min m0, min W = 3 m0 + 2 m1, min s01}
	struct Node { int m0, W, s01; };
	vector<Node> dp((size_t)(C + 1) * (C + 1) * 8, {INF, INF, INF});
	auto at = [&](int c0, int c1, int r4, int r2) -> Node& {
		return dp[(((size_t)c0 * (C + 1) + c1) * 4 + r4) * 2 + r2];
	};
	at(0, 0, 0, 0) = {0, 0, 0};
	for (long long v : cards) {
		int vi = (int)v;
		for (int c0 = C; c0 >= 0; c0--) {
			for (int c1 = C; c1 >= 0; c1--) {
				for (int r4 = 0; r4 < 4; r4++) {
					for (int r2 = 0; r2 < 2; r2++) {
						Node cur = at(c0, c1, r4, r2);
						if (cur.m0 == INF) continue;
						// card to phase 0
						if (c0 + 1 <= C) {
							Node &nx = at(c0 + 1, c1, (r4 + vi) & 3, (r2 + vi) & 1);
							nx.m0 = min(nx.m0, cur.m0 + vi);
							nx.W = min(nx.W, cur.W + 3 * vi);
							nx.s01 = min(nx.s01, cur.s01 + vi);
						}
						// card to phase 1
						if (c1 + 1 <= C) {
							Node &nx = at(c0, c1 + 1, r4, (r2 + vi) & 1);
							nx.m0 = min(nx.m0, cur.m0);
							nx.W = min(nx.W, cur.W + 2 * vi);
							nx.s01 = min(nx.s01, cur.s01 + vi);
						}
					}
				}
			}
		}
	}

	long long answer = 0;
	// p = my half position (1-based among my turns), 1..N
	for (int p = 1; p <= N; p++) {
		long long F0, F1, F2;
		int c0, c1;
		if (p <= hf) { // case A: my half first (hf is 0-based; p <= hf means p < hf+1)
			c0 = p - 1;
			c1 = hf - p;
			F0 = frPref[p];                 // friend cards 1..p (1-based)
			F1 = frPref[hf] - frPref[p];    // friend cards p+1..hf (1-based), i.e. before his half
			F2 = frPref[N] - frPref[hf + 1]; // friend cards after his half
		} else { // case B: friend's half first
			c0 = hf;
			c1 = p - hf - 1;
			F0 = frPref[hf];                  // friend cards before his half
			F1 = frPref[p] - frPref[hf + 1];  // friend cards hf+2..p (1-based)
			F2 = frPref[N] - frPref[p];       // friend cards after position p
		}
		if (c0 > C || c1 > C || c0 + c1 > C) continue;
		long long K = F0 + F1;
		long long best = LLONG_MIN; // best phi
		for (int r4 = 0; r4 < 4; r4++) {
			for (int r2 = 0; r2 < 2; r2++) {
				Node nd = at(c0, c1, r4, r2);
				if (nd.m0 == INF) continue;
				bool m0OddParity = ((F0 + r4) & 1LL) != 0; // (F0 + m0) odd?
				if (m0OddParity) {
					// loss = 0. P1 if (K + s01) odd; P2 if (K + s01) even.
					if ( ((K + r2) & 1LL) != 0 ) {
						best = max(best, K); // phi = K - 0
					} else {
						// P2 odd case: phi = (K - s01) / 2, minimise s01
						long long phi = (K - nd.s01) / 2;
						best = max(best, phi);
					}
				} else {
					// F0 + m0 even. loss from the exact min m0 in this class:
					long long lossM0 = (F0 + nd.m0) / 2;
					if ( ((K + r2 - lossM0) & 1LL) != 0 ) {
						best = max(best, K - lossM0); // P1
					}
					// P2 even case via min W in this class:
					long long lossPlusS01 = (F0 + nd.W) / 2; // = loss + s01
					long long lossParity = ((F0 + r4) % 4) / 2; // loss mod 2
					if ( ((K + r2 - lossParity) & 1LL) == 0 ) {
						long long phi = (K - lossPlusS01) / 2;
						best = max(best, phi);
					}
				}
			}
		}
		if (best != LLONG_MIN) answer = max(answer, F2 + M + best);
	}
	cout << answer << "\n";
	return 0;
}
