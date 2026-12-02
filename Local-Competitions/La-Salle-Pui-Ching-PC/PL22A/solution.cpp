// PL22A - Advertere Augmento
// At each stage one of two gates (+v, -v or *v) is applied
// to the current power level. Every gate operation is
// monotone in the current value (increasing, or
// decreasing for multiplication by a negative), so the
// set of reachable values after each stage has its
// extremes attained from the previous stage's extremes:
// tracking only the minimum and maximum reachable value
// is exact. The answer is the maximum after all stages.
#include <bits/stdc++.h>
using namespace std;

static long long applyOp(char c, long long v, long long x) {
	if (c == '+') return x + v;
	if (c == '-') return x - v;
	return x * v; // '*'
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	long long lo = 0, hi = 0;
	string line;
	getline(cin, line);
	for (int i = 0; i < N; i++) {
		// The statement describes 4 tokens (C V C V) but the samples use
		// 2 joined tokens (e.g. "+2", "*-1", "+-2"). Accept both.
		char c1 = 0, c2 = 0;
		long long v1 = 0, v2 = 0;
		string got;
		do { if (!getline(cin, got)) got = ""; } while (got.size() && got.back() == '\r');
		stringstream ss(got);
		vector<string> tok;
		for (string s; ss >> s;) tok.push_back(s);
		auto parseJoined = [](const string& s, char& c, long long& v) {
			c = s[0];
			v = stoll(s.substr(1));
		};
		if (tok.size() == 4) {
			c1 = tok[0][0]; v1 = stoll(tok[1]);
			c2 = tok[2][0]; v2 = stoll(tok[3]);
		} else if (tok.size() == 2) {
			parseJoined(tok[0], c1, v1);
			parseJoined(tok[1], c2, v2);
		}
		long long nlo = LLONG_MAX, nhi = LLONG_MIN;
		for (long long x : {lo, hi}) {
			for (auto [c, v] : {pair{c1, v1}, pair{c2, v2}}) {
				long long y = applyOp(c, v, x);
				nlo = min(nlo, y);
				nhi = max(nhi, y);
			}
		}
		lo = nlo;
		hi = nhi;
	}
	cout << hi << "\n";
	return 0;
}
