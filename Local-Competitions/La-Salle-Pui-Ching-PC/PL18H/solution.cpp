// PL18H Handicap
// For a query (X, Y) let diff0 = Y - X. A handicap i is
// valid iff D[i] < Y; its difference is |diff0 - D[i]|.
// D is increasing, so the best valid candidates are the
// D values bracketing diff0. A handicap is chosen only
// if its difference is strictly smaller than diff0
// (no-handicap wins ties); among handicaps the smaller
// index wins ties, i.e. the lower D on an exact split.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	vector<long long> D(N);
	for (int i = 0; i < N; i++) cin >> D[i];
	int Q;
	cin >> Q;
	while (Q--) {
		long long X, Y;
		cin >> X >> Y;
		long long diff0 = Y - X;
		// valid indices: D[i] < Y  -> i < upper_bound(D, Y-1)
		int valid = lower_bound(D.begin(), D.end(), Y) - D.begin(); // count of D[i] < Y
		int answer = 0;
		if (valid > 0) {
			int pos = lower_bound(D.begin(), D.begin() + valid, diff0) - D.begin();
			long long bestDiff = -1;
			int bestIdx = -1;
			for (int j = pos - 1; j <= pos; j++) {
				if (j < 0 || j >= valid) continue;
				long long dd = llabs(D[j] - diff0);
				if (bestDiff < 0 || dd < bestDiff) { bestDiff = dd; bestIdx = j; }
			}
			if (bestIdx >= 0 && bestDiff < diff0) answer = bestIdx + 1;
		}
		cout << answer << "\n";
	}
	return 0;
}
