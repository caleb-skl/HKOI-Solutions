// J141 Phone Menu: the loaded pages 1..L(t) form a cycle, with
// L(t) = min(N, M * (floor(t / T_m) + 1)). An optimal route waits
// at page 1, optionally hops once (moving left from page 1 lands
// on the last loaded page at the moment the move starts), then
// walks monotonically to page K; returning to page 1 or hopping
// twice is never better than waiting at page 1 and hopping once.
// Walking right is a release-time chain: a move onto page q can
// only START once q is loaded (at (ceil(q/M) - 1) * T_m), so it
// completes at load time + T_s at the earliest -- the sample's
// worked example confirms this: the hop in sample 1 departs at
// t = 10, after pages 1-6 load, and arrives at t = 11, not 10.
// The blocking term is linear in the batch index, so only the
// first and last batches matter. Walking down from the first frontier >= K is
// the left strategy. The answer is the minimum over: walking
// right from page 1, hopping to the first frontier >= K and
// walking down, and hopping to the frontier one or all batches
// below K and walking up.
#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const i64 INF64 = (i64)4e18;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	i64 N, M, K, Tm, Ts;
	if (!(cin >> N >> M >> K >> Tm >> Ts)) return 0;
	if (K == 1) {
		cout << 0 << "\n";
		return 0;
	}
	i64 batchesK = (K + M - 1) / M;          // ceil(K / M)
	i64 tK = (batchesK - 1) * Tm;            // when page K loads
	i64 LK = min(N, batchesK * M);           // first frontier >= K
	// term for entering the last batch while walking up: the move
	// onto its first page starts at t_K at the earliest and takes
	// T_s, then the remaining pages of the batch are walked:
	// t_K + T_s + (K - (batchesK - 1) * M - 1) * T_s
	i64 lastBatch = tK + Ts + (K - (batchesK - 1) * M - 1) * Ts;

	i64 ans = INF64;
	// (A) walk right from page 1
	{
		i64 best = (K - 1) * Ts;
		if (K > M) best = max(best, Tm + Ts + (K - M - 1) * Ts);
		if (batchesK >= 2) best = max(best, lastBatch);
		ans = min(ans, best);
	}
	// (B-down) hop to the first frontier >= K, walk down
	{
		i64 j = batchesK - 1;                // hop departs at j * T_m
		i64 Aj = j * Tm + Ts;                // arrival on the frontier
		ans = min(ans, Aj + (LK - K) * Ts);
	}
	// (B-up) hop to frontier F_j = (j + 1) * M < K, walk up
	for (i64 j : {0LL, batchesK - 2}) {
		if (j < 0 || j > batchesK - 2) continue;
		i64 F = (j + 1) * M;
		if (F >= K) continue;
		i64 Aj = j * Tm + Ts;
		i64 best = Aj + (K - F) * Ts;
		best = max(best, (j + 1) * Tm + Ts + (K - (j + 2) * M - 1) * Ts);
		best = max(best, lastBatch);
		ans = min(ans, best);
	}
	cout << ans << "\n";
	return 0;
}
