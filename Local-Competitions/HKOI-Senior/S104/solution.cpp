// S104 OI Football Team
// Each round: the holder makes K passes, alternating farthest
// (odd-numbered passes) and nearest (even-numbered), as the sample
// sequence 1->5 (farthest), 5->2 (nearest), 2->1 (farthest) shows;
// then the holder passes to the nearest remaining player and leaves,
// and the recipient starts the next round. Ties are broken by the
// smaller player number (the page states no rule). Within a round
// the alive set is fixed, so the pass walk is a walk on
// (holder, parity) states - at most 2N states - and cycles are
// skipped arithmetically, making K up to 50000 cheap.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	long long K;
	if (!(cin >> N >> K)) return 0;
	vector<long long> X(N), Y(N);
	for (int i = 0; i < N; i++) cin >> X[i] >> Y[i];
	auto dist2 = [&](int a, int b) {
		long long dx = X[a] - X[b], dy = Y[a] - Y[b];
		return dx * dx + dy * dy;
	};
	vector<int> alive(N);
	iota(alive.begin(), alive.end(), 0);
	int holder = 0; // player 1 (index 0)
	vector<int> farTo(N), nearTo(N);
	vector<int> seen(2 * N);
	while ((int)alive.size() > 1) {
		int A = alive.size();
		vector<char> inAlive(N, 0);
		for (int v : alive) inAlive[v] = 1;
		for (int u : alive) {
			long long bestF = -1, bestN = LLONG_MAX;
			int bf = -1, bn = -1;
			for (int v : alive) {
				if (v == u) continue;
				long long d = dist2(u, v);
				if (d > bestF || (d == bestF && v < bf)) { bestF = d; bf = v; }
				if (d < bestN || (d == bestN && v < bn)) { bestN = d; bn = v; }
			}
			farTo[u] = bf;
			nearTo[u] = bn;
		}
		// walk K passes from (holder, parity 0 = next pass is farthest)
		fill(seen.begin(), seen.end(), -1);
		int u = holder, parity = 0;
		long long step = 0;
		while (step < K) {
			int state = u * 2 + parity;
			if (seen[state] != -1) {
				long long cyc = step - seen[state];
				if (cyc > 0) {
					long long skip = (K - step) / cyc;
					if (skip > 0) { step += skip * cyc; continue; }
				}
			}
			seen[state] = (int)step;
			u = (parity == 0 ? farTo[u] : nearTo[u]);
			parity ^= 1;
			step++;
		}
		int recipient = nearTo[u];
		// holder u leaves
		alive.erase(remove(alive.begin(), alive.end(), u), alive.end());
		holder = recipient;
		(void)A;
	}
	cout << alive[0] + 1 << "\n";
	return 0;
}
