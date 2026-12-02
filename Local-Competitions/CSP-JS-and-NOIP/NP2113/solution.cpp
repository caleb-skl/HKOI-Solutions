// NP2113 - Palindrome (palin)
// Each value 1..n appears twice in a. Take elements
// from either end to build b; decide whether b can be
// a palindrome and output the lexicographically
// smallest L/R operation string, or -1.
// The first n picks must take exactly one copy of each
// value; the remaining copies are then forced to be
// taken in the reverse order (the mirror phase). A
// mirror phase is feasible iff the twin positions, in
// the order they were added, each lie outside the
// current [min, max] range of the previous twins (so
// that each is at an end when its turn comes).
// Greedy: fix the first pick (L, then R). At each step,
// among the ends that are not pending twins and whose
// twin would expand the range, take the one whose twin
// expands the range least (ties prefer L); then run the
// forced mirror phase. O(n) per test case.
#include <bits/stdc++.h>
using namespace std;

string attempt(const vector<int>& a, const vector<int>& twin, int first) {
	int n2 = (int)a.size(), n = n2 / 2;
	int l = 0, r = n2 - 1;
	string ops;
	ops.reserve(n2);
	vector<int> pending;
	pending.reserve(n);
	vector<char> isPend(n2, 0);
	int x;
	if (first == 0) { x = l++; ops.push_back('L'); }
	else { x = r--; ops.push_back('R'); }
	int tw = twin[x];
	pending.push_back(tw);
	isPend[tw] = 1;
	int tL = tw, tR = tw;
	for (int picks = 1; picks < n; picks++) {
		int bestD = INT_MAX, bestEnd = -1;
		for (int end = 0; end < 2; end++) {
			int p = (end == 0 ? l : r);
			if (isPend[p]) continue;
			int t = twin[p];
			int d;
			if (t < tL) d = tL - t;
			else if (t > tR) d = t - tR;
			else continue; // twin inside the range: illegal move
			if (d < bestD) { bestD = d; bestEnd = end; }
		}
		if (bestEnd < 0) return "";
		if (bestEnd == 0) { x = l++; ops.push_back('L'); }
		else { x = r--; ops.push_back('R'); }
		tw = twin[x];
		pending.push_back(tw);
		isPend[tw] = 1;
		tL = min(tL, tw);
		tR = max(tR, tw);
	}
	for (int i = (int)pending.size() - 1; i >= 0; i--) {
		int tp = pending[i];
		if (tp == l) { ops.push_back('L'); l++; }
		else if (tp == r) { ops.push_back('R'); r--; }
		else return "";
	}
	if (l != r + 1) return "";
	return ops;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!freopen("palin.in", "r", stdin)) return 0;
	freopen("palin.out", "w", stdout);
	int T;
	if (!(cin >> T)) return 0;
	while (T--) {
		int n;
		cin >> n;
		int n2 = 2 * n;
		vector<int> a(n2);
		for (int i = 0; i < n2; i++) cin >> a[i];
		vector<int> firstPos(n + 1, -1), twin(n2, -1);
		for (int i = 0; i < n2; i++) {
			int v = a[i];
			if (firstPos[v] < 0) firstPos[v] = i;
			else { twin[firstPos[v]] = i; twin[i] = firstPos[v]; }
		}
		string ans = attempt(a, twin, 0);
		if (ans.empty()) ans = attempt(a, twin, 1);
		if (ans.empty()) ans = "-1";
		cout << ans << "\n";
	}
	return 0;
}
