// PL18F Final Fixture
// Scorelines are unbounded, so goal margins can be
// made arbitrarily large in a chosen direction.
// Best rank of X: X wins its game hugely, so X's final
// points are P_X + 3 with GD/GS beyond any other team;
// another team then finishes above X iff its final
// points exceed P_X + 3. Its own opponent scores 0
// points (loses), and each other pair independently
// picks the outcome (3-0, 1-1, 0-3) minimising the
// number of members above the threshold.
// Worst rank of X: X loses hugely (points P_X, GD below
// everyone); another team finishes above X iff its
// final points are >= P_X (points tie is broken by GD,
// which can always be arranged in the other's favour).
// X's opponent gains 3 points; each other pair picks
// the outcome maximising the count.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	vector<int> opp(N + 1, 0);
	vector<pair<int, int>> pairs;
	for (int i = 0; i < N / 2; i++) {
		int A, B;
		cin >> A >> B;
		opp[A] = B;
		opp[B] = A;
		pairs.push_back({A, B});
	}
	vector<long long> P(N + 1), S(N + 1), C(N + 1);
	for (int i = 1; i <= N; i++) cin >> P[i] >> S[i] >> C[i];
	for (int x = 1; x <= N; x++) {
		long long Tbest = P[x] + 3;
		long long Tworst = P[x];
		int best = 1, worst = 1;
		int y = opp[x];
		if (P[y] > Tbest) best += 1;
		if (P[y] + 3 >= Tworst) worst += 1;
		for (auto& pr : pairs) {
			int z = pr.first, w = pr.second;
			if (z == x || z == y) continue;
			int outcomesBest[3], outcomesWorst[3];
			long long pz[3] = {P[z] + 3, P[z] + 1, P[z]};
			long long pw[3] = {P[w], P[w] + 1, P[w] + 3};
			int mn = 3, mx = 0;
			for (int o = 0; o < 3; o++) {
				int cb = (pz[o] > Tbest) + (pw[o] > Tbest);
				int cw = (pz[o] >= Tworst) + (pw[o] >= Tworst);
				mn = min(mn, cb);
				mx = max(mx, cw);
			}
			best += mn;
			worst += mx;
		}
		cout << best << ' ' << worst << "\n";
	}
	return 0;
}
