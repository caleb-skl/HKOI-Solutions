// J154 Father's Will: house i costs H_i * c(year mod 4) with
// c = (1, 2, 3, 2). Total wealth W = cash + current house price
// is unchanged by a swap; holding house i for a year changes W by
// H_i * (change in c). So only (W, phase) matters: on a rising
// year hold the most expensive affordable house, on a falling
// year hold the cheapest house overall -- a coupling argument
// shows more wealth is never worse, so this greedy maximises W
// at every future year. House N is bought at the first year whose
// start has W >= H_N * c. If one full cycle changes W by
// Delta <= 0, W never grows again (the affordable maxima are
// monotone in W) and the answer is Impossible; if Delta > 0,
// skip whole cycles while no affordability threshold -- a house
// price at a rise phase, or house N's price at any phase -- is
// crossed, so only O(N) single years are ever simulated.
#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const i64 INF64 = (i64)4e18;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	i64 M;
	if (!(cin >> N >> M)) return 0;
	vector<i64> H(N);
	for (int i = 0; i < N; i++) cin >> H[i];
	i64 target = H[N - 1];
	i64 hmin = *min_element(H.begin(), H.end());
	vector<i64> sortedH = H;
	sort(sortedH.begin(), sortedH.end());
	auto maxAffordable = [&](__int128 W, i64 c) -> i64 {
		// largest H_i with H_i * c <= W (W >= current house price >= c)
		i64 lo = 0, hi = N; // sortedH[lo - 1] affordable
		while (lo < hi) {
			i64 mid = (lo + hi + 1) / 2;
			if ((__int128)sortedH[mid - 1] * c <= W) lo = mid;
			else hi = mid - 1;
		}
		return sortedH[lo - 1];
	};
	const i64 cyc[4] = {1, 2, 3, 2};
	__int128 W = (__int128)M + H[0];
	i64 year = 0;
	int phase = 0;
	__int128 cycleStartW = W;
	i64 holdRise[2] = {0, 0}; // houses held over phases 0 and 1 of this cycle
	while (true) {
		if (W >= (__int128)target * cyc[phase]) {
			cout << year << "\n";
			return 0;
		}
		if (phase == 0) cycleStartW = W;
		i64 hold;
		if (phase == 0 || phase == 1) {
			hold = maxAffordable(W, cyc[phase]);
			holdRise[phase] = hold;
		} else {
			hold = hmin;
		}
		W += (__int128)hold * (cyc[(phase + 1) & 3] - cyc[phase]);
		year++;
		phase = (phase + 1) & 3;
		if (phase == 0) {
			__int128 delta = W - cycleStartW;
			if (delta <= 0) {
				cout << "Impossible\n";
				return 0;
			}
			// offsets of phase wealths within the cycle just ended
			__int128 off[4];
			off[0] = 0;
			off[1] = off[0] + holdRise[0];
			off[2] = off[1] + holdRise[1];
			off[3] = off[2] - hmin;
			// next cycle-start wealth at which behaviour changes
			__int128 tstar = -1; // -1 = none found yet
			auto consider = [&](__int128 t) {
				if (t > cycleStartW && (tstar == -1 || t < tstar)) tstar = t;
			};
			for (i64 h : sortedH) {
				consider((__int128)h * 1 - off[0]);
				consider((__int128)h * 2 - off[1]);
			}
			for (int p = 0; p < 4; p++) consider((__int128)target * cyc[p] - off[p]);
			if (tstar != -1) {
				// skip k whole cycles staying strictly below tstar
				__int128 gap = tstar - 1 - W; // W == cycleStartW + delta
				if (gap >= delta) {
					i64 k = (i64)(gap / delta);
					W += (__int128)k * delta;
					year += 4 * k;
				}
			}
		}
	}
}
