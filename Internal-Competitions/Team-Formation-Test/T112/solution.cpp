// T112 Tetrisudoku
// Field width 6. A piece (2x3, containing 1..6 once) is placed at a
// horizontal offset x in {0..3}; after landing, each of its columns
// slides down independently onto that field column's stack. A column
// scores 1 if the piece's lower-row value equals the stack's previous
// top value (empty column scores 0); the column's new top is the
// piece's upper-row value. Columns never interact otherwise, so the
// whole state is the 6 column tops in {0..6}: DP over the pieces with
// base-7 encoded states.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	vector<array<int, 3>> top(N), bot(N);
	for (int i = 0; i < N; i++) {
		for (int c = 0; c < 3; c++) cin >> top[i][c];
		for (int c = 0; c < 3; c++) cin >> bot[i][c];
	}
	const int S = 117649; // 7^6
	const short NEG = -1;
	vector<short> dp(S, NEG), ndp(S, NEG);
	vector<int> pw(6);
	pw[0] = 1;
	for (int i = 1; i < 6; i++) pw[i] = pw[i - 1] * 7;
	dp[0] = 0;
	vector<int> active, nactive;
	active.push_back(0);
	vector<char> inNext(S, 0);
	array<int, 6> tops;
	for (int i = 0; i < N; i++) {
		nactive.clear();
		for (int s : active) {
			int tmp = s;
			for (int c = 0; c < 6; c++) { tops[c] = tmp % 7; tmp /= 7; }
			for (int x = 0; x <= 3; x++) {
				int gain = 0;
				int ns = s;
				for (int c = 0; c < 3; c++) {
					int col = x + c;
					if (tops[col] != 0 && tops[col] == bot[i][c]) gain++;
					ns += (top[i][c] - tops[col]) * pw[col];
				}
				short val = dp[s] + (short)gain;
				if (val > ndp[ns]) {
					if (ndp[ns] == NEG && !inNext[ns]) { inNext[ns] = 1; nactive.push_back(ns); }
					ndp[ns] = val;
				}
			}
		}
		for (int s : active) dp[s] = NEG;
		for (int s : nactive) inNext[s] = 0;
		dp.swap(ndp);
		active.swap(nactive);
	}
	int ans = 0;
	for (int s : active) ans = max(ans, (int)dp[s]);
	cout << ans << "\n";
	return 0;
}
