// S193 Alice's Housekeeper
// The menu is cyclic: after day N it repeats from day 1, so the new menu
// T (over the first K letters) must satisfy T_i != T_{i+1} for all i,
// including T_N != T_1. Replace as few characters of S as possible.
// N = 1 is impossible (day 1 follows itself); K = 2 with odd N is
// impossible (an odd cycle is not 2-colourable).
// Minimum replacements = min-cost proper colouring of a cycle, where
// colouring position i with colour c costs 0 if c == S_i else 1
// (positions whose letter is outside the first K can never be kept).
// Pass 1: DP over (end colour, start colour) pairs with the
// min/second-min transition - O(N K^2) time, O(K^2) memory - to find the
// optimal value and an optimal start colour s*. Pass 2: chain DP for
// start s* only, storing every row, then backtrack. O(N K) memory.
#include <bits/stdc++.h>
using namespace std;
const int INF = 1e9;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, K;
	string S;
	if (!(cin >> N >> K)) return 0;
	cin >> S;
	if (N == 1) {
		cout << "Impossible\n";
		return 0;
	}
	vector<int> sc(N);
	for (int i = 0; i < N; i++) {
		int c = S[i] - 'a';
		sc[i] = (c < K ? c : -1);
	}
	auto costAt = [&](int i, int c) { return sc[i] == c ? 0 : 1; };

	// Pass 1 over candidate start colours: every distinct letter of S
	// (within the alphabet), plus one representative unused colour -
	// unused colours are interchangeable as starts. buf[cb][startIdx][end].
	vector<int> starts;
	{
		bool used[26] = {};
		for (int c : sc) if (c >= 0) used[c] = true;
		for (int c = 0; c < K; c++) if (used[c]) starts.push_back(c);
		for (int c = 0; c < K; c++) if (!used[c]) { starts.push_back(c); break; }
	}
	int NS = starts.size();
	static int buf[2][26][26];
	int cb = 0;
	for (int si = 0; si < NS; si++)
		for (int e = 0; e < K; e++)
			buf[0][si][e] = (e == starts[si] ? costAt(0, e) : INF);
	for (int i = 1; i < N; i++) {
		int sci = sc[i];
		auto &dp = buf[cb];
		auto &ndp = buf[cb ^ 1];
		for (int si = 0; si < NS; si++) {
			int m1 = INF, m2 = INF, am = -1;
			for (int e = 0; e < K; e++) {
				int v = dp[si][e];
				if (v < m1) { m2 = m1; m1 = v; am = e; }
				else if (v < m2) { m2 = v; }
			}
			// ndp[c] = m1 + (c != sci) for all c, except ndp[am] uses m2.
			int fill = m1 + 1;
			for (int c = 0; c < K; c++) ndp[si][c] = fill;
			if (sci >= 0) ndp[si][sci] = m1;
			ndp[si][am] = m2 + (am != sci ? 1 : 0);
		}
		cb ^= 1;
	}
	int best = INF, bestStart = -1, bestEnd = -1;
	for (int si = 0; si < NS; si++)
		for (int e = 0; e < K; e++) {
			if (e == starts[si]) continue; // cyclic condition T_N != T_1
			if (buf[cb][si][e] < best) { best = buf[cb][si][e]; bestStart = starts[si]; bestEnd = e; }
		}
	if (best >= INF) {
		cout << "Impossible\n";
		return 0;
	}

	// Pass 2: forward DP for start = bestStart, storing all rows.
	vector<array<int, 26>> rows(N);
	for (int c = 0; c < K; c++) rows[0][c] = (c == bestStart ? costAt(0, c) : INF);
	for (int i = 1; i < N; i++) {
		int m1 = INF, m2 = INF, am = -1;
		for (int e = 0; e < K; e++) {
			int v = rows[i - 1][e];
			if (v < m1) { m2 = m1; m1 = v; am = e; }
			else if (v < m2) { m2 = v; }
		}
		for (int c = 0; c < K; c++) {
			int base = (am != c ? m1 : m2);
			rows[i][c] = base >= INF ? INF : base + costAt(i, c);
		}
	}
	// Backtrack from (N-1, bestEnd).
	string T(N, 'a');
	int cur = bestEnd;
	T[N - 1] = char('a' + cur);
	for (int i = N - 1; i >= 1; i--) {
		int want = rows[i][cur] - costAt(i, cur);
		int prev = -1;
		for (int e = 0; e < K; e++) {
			if (e != cur && rows[i - 1][e] == want) { prev = e; break; }
		}
		cur = prev;
		T[i - 1] = char('a' + cur);
	}
	cout << best << "\n" << T << "\n";
	return 0;
}
