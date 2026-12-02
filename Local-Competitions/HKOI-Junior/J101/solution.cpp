// J101 Numpad: the pad is a full 4 x 3 grid of squares:
//   7 8 9 / 4 5 6 / 1 2 3 / 0 0 .
// so the move count between squares is the Manhattan distance.
// The finger starts on 5. Typing a digit costs the distance to
// (a square of) its key; since key 0 spans two squares, run a
// DP over the 12 squares tracking where the finger rests after
// each digit. N has up to 30 digits and is read as a string.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	string s;
	if (!(cin >> s)) return 0;
	// square index r * 3 + c; key squares per digit
	auto sq = [](int r, int c) { return r * 3 + c; };
	vector<vector<int>> keySq(10);
	keySq[7] = {sq(0, 0)}; keySq[8] = {sq(0, 1)}; keySq[9] = {sq(0, 2)};
	keySq[4] = {sq(1, 0)}; keySq[5] = {sq(1, 1)}; keySq[6] = {sq(1, 2)};
	keySq[1] = {sq(2, 0)}; keySq[2] = {sq(2, 1)}; keySq[3] = {sq(2, 2)};
	keySq[0] = {sq(3, 0), sq(3, 1)};
	auto dist = [&](int a, int b) {
		return abs(a / 3 - b / 3) + abs(a % 3 - b % 3);
	};
	const int INF = 1e9;
	vector<int> dp(12, INF), ndp(12, INF);
	dp[sq(1, 1)] = 0; // start on key 5 without having typed anything
	// the first digit also starts from key 5
	for (char ch : s) {
		int d = ch - '0';
		fill(ndp.begin(), ndp.end(), INF);
		for (int from = 0; from < 12; from++) {
			if (dp[from] == INF) continue;
			for (int to : keySq[d]) ndp[to] = min(ndp[to], dp[from] + dist(from, to));
		}
		dp = ndp;
	}
	int ans = INF;
	for (int v : dp) ans = min(ans, v);
	cout << ans << "\n";
	return 0;
}
