// J094 Full: a passenger boarding at stop i pays N - i, so
// fares decrease along the route. Let x_i be the boardings at
// intermediate stop i. Capacity gives prefix constraints
// sum_{t<=j} x_t <= M - K + sum_{t<=j} Q_t for every j, and the
// company rule forces x_i >= 1 wherever someone waits. Assign
// the mandatory boardings first, then hand out extra boardings
// greedily from the earliest stop, each limited by the minimum
// remaining prefix slack over all j >= i (suffix minima).
#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	i64 M, K;
	if (!(cin >> N >> M >> K)) return 0;
	int S = N - 2; // intermediate stops 2..N-1, indexed 0..S-1
	vector<i64> W(max(0, S)), Q(max(0, S));
	for (int i = 0; i < S; i++) cin >> W[i];
	for (int i = 0; i < S; i++) cin >> Q[i];
	vector<i64> x(max(0, S), 0);
	if (S > 0) {
		vector<i64> cap(S), mandPref(S), slack(S);
		i64 qsum = 0, msum = 0;
		for (int j = 0; j < S; j++) {
			qsum += Q[j];
			msum += (W[j] > 0) ? 1 : 0;
			cap[j] = M - K + qsum;
			mandPref[j] = msum;
			slack[j] = cap[j] - mandPref[j];
		}
		vector<i64> sufMin(S + 1, (i64)4e18);
		for (int j = S - 1; j >= 0; j--) sufMin[j] = min(sufMin[j + 1], slack[j]);
		i64 extraPref = 0;
		for (int i = 0; i < S; i++) {
			i64 mand = (W[i] > 0) ? 1 : 0;
			i64 room = sufMin[i] - extraPref;
			i64 extra = min(W[i] - mand, room);
			if (extra < 0) extra = 0; // cannot happen: a solution is guaranteed
			x[i] = mand + extra;
			extraPref += extra;
		}
	}
	i64 income = (N - 1) * K;
	for (int i = 0; i < S; i++) income += (N - (i + 2)) * x[i];
	cout << income << "\n";
	cout << K;
	for (int i = 0; i < S; i++) cout << ' ' << x[i];
	cout << "\n";
	return 0;
}
