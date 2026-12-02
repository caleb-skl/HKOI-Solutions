// S262 Even the Rhythm: choose a divisor X_i of each A_i with
// total notes sum A_i / X_i <= K, minimising max X - min X.
// For a window [L, R] the best choice per bar is the largest
// divisor of A_i inside the window (fewest notes); a window
// is feasible iff every bar has such a divisor and the note
// total fits. Feasibility is monotone in R for fixed L, and
// the minimal feasible R is non-decreasing in L, so a
// two-pointer sweep over the distinct divisor values finds
// the narrowest feasible window. Per distinct A value, the
// pointer to its largest divisor <= R advances monotonically
// through its divisor list; divisor buckets drive the events
// and lazy buckets track which groups fall out of coverage
// when L passes their current divisor.
#include <bits/stdc++.h>
using namespace std;

struct Group {
	int val, cnt;
	vector<int> divs;
	int hi = -1;
	bool covered = false;
};

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	long long K;
	if (!(cin >> N >> K)) return 0;
	vector<int> A(N);
	int maxA = 0;
	for (int i = 0; i < N; i++) {
		cin >> A[i];
		maxA = max(maxA, A[i]);
	}
	vector<int> cntV(maxA + 1, 0);
	for (int v : A) cntV[v]++;
	vector<Group> groups;
	vector<int> groupOf(maxA + 1, -1);
	for (int v = 1; v <= maxA; v++)
		if (cntV[v]) {
			groupOf[v] = (int)groups.size();
			groups.push_back({v, cntV[v], {}, -1, false});
		}
	vector<vector<int>> bucket(maxA + 1);
	for (int d = 1; d <= maxA; d++)
		for (int m = d; m <= maxA; m += d)
			if (groupOf[m] >= 0) {
				bucket[d].push_back(groupOf[m]);
				groups[groupOf[m]].divs.push_back(d);
			}
	vector<char> inV(maxA + 1, 0);
	for (auto& g : groups) for (int d : g.divs) inV[d] = 1;
	vector<int> V;
	for (int d = 1; d <= maxA; d++) if (inV[d]) V.push_back(d);
	int Vsz = (int)V.size();
	vector<vector<int>> bucketC(maxA + 1);
	long long notes = 0, coveredBars = 0;
	auto uncover = [&](Group& g) {
		if (!g.covered) return;
		g.covered = false;
		notes -= (long long)g.cnt * (g.val / g.divs[g.hi]);
		coveredBars -= g.cnt;
	};
	int r = -1;
	long long bestW = LLONG_MAX;
	int bestL = 1, bestR = maxA;
	for (int l = 0; l < Vsz; l++) {
		int L = V[l];
		if (l > 0) {
			int d = V[l - 1];
			for (int gi : bucketC[d]) {
				Group& g = groups[gi];
				if (g.covered && g.divs[g.hi] == d) uncover(g);
			}
		}
		if (r < l - 1) r = l - 1;
		while (true) {
			if (coveredBars == N && notes <= K) break;
			if (r + 1 >= Vsz) break;
			r++;
			int d = V[r];
			for (int gi : bucket[d]) {
				Group& g = groups[gi];
				if (g.covered) uncover(g);
				g.hi++;
				if (d >= L) {
					g.covered = true;
					notes += (long long)g.cnt * (g.val / d);
					coveredBars += g.cnt;
					bucketC[d].push_back(gi);
				}
			}
		}
		if (coveredBars == N && notes <= K) {
			long long w = (long long)V[r] - L;
			if (w < bestW) {
				bestW = w;
				bestL = L;
				bestR = V[r];
			}
		}
	}
	vector<int> groupX(groups.size());
	for (size_t gi = 0; gi < groups.size(); gi++) {
		auto& dv = groups[gi].divs;
		int idx = int(upper_bound(dv.begin(), dv.end(), bestR) - dv.begin()) - 1;
		groupX[gi] = dv[idx];
	}
	vector<int> X(N);
	for (int i = 0; i < N; i++) X[i] = groupX[groupOf[A[i]]];
	int mn = *min_element(X.begin(), X.end());
	int mx = *max_element(X.begin(), X.end());
	cout << (mx - mn) << "\n";
	for (int i = 0; i < N; i++) {
		if (i) cout << ' ';
		cout << X[i];
	}
	cout << "\n";
	return 0;
}
