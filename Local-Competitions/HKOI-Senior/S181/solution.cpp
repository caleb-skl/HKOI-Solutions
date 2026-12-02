// S181 Odd is Odd
// Moving one nugget between adjacent plates toggles both plates' parity.
// Toggling edge (i, i+1) costs C (left move from i) or D (right move from
// i+1); orienting each connected component of the toggle set uniformly
// shows an optimal solution pays min(C, D) per toggled edge, with nugget
// counts staying feasible (paths are oriented from one odd endpoint to
// the other, and odd plates hold >= 1 nugget). So the problem is a
// minimum T-join on the cycle graph with uniform edge weight
// w = min(C, D), where T = set of odd plates.
// On a cycle, a T-join restricted to an arc between two consecutive odd
// plates is either empty or the whole arc (internal vertices need even
// degree), so the join is one of the two alternating unions of arcs.
// Answer: -1 if the number of odd plates is odd; 0 if none; otherwise
// w * min(sum of even-indexed arc lengths, sum of odd-indexed ones).
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long N, C, D;
	if (!(cin >> N >> C >> D)) return 0;
	vector<long long> oddPos;
	for (long long i = 0; i < N; i++) {
		long long a;
		cin >> a;
		if (a % 2 != 0) oddPos.push_back(i);
	}
	if (oddPos.size() % 2 == 1) {
		cout << -1 << "\n";
		return 0;
	}
	if (oddPos.empty()) {
		cout << 0 << "\n";
		return 0;
	}
	long long t = oddPos.size();
	long long alt[2] = {0, 0};
	for (long long k = 0; k < t; k++) {
		long long cur = oddPos[k];
		long long nxt = oddPos[(k + 1) % t];
		long long arc = (nxt - cur + N) % N; // edges from cur to nxt clockwise
		alt[k % 2] += arc;
	}
	cout << min(C, D) * min(alt[0], alt[1]) << "\n";
	return 0;
}
