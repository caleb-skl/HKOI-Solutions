// PL16D Archery
// Compare totals; ties broken by the number of 10s (X
// included), then by the number of Xs; otherwise Shoot-off.
#include <bits/stdc++.h>
using namespace std;
struct Score { int total = 0, tens = 0, xs = 0; };
static Score readScore(int n) {
	Score s;
	for (int i = 0; i < n; i++) {
		string t; cin >> t;
		if (t == "M") {}
		else if (t == "X") { s.total += 10; s.tens++; s.xs++; }
		else {
			int v = stoi(t);
			s.total += v;
			if (v == 10) s.tens++;
		}
	}
	return s;
}
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	Score a = readScore(N), b = readScore(N);
	int cmp = 0;
	if (a.total != b.total) cmp = a.total > b.total ? 1 : -1;
	else if (a.tens != b.tens) cmp = a.tens > b.tens ? 1 : -1;
	else if (a.xs != b.xs) cmp = a.xs > b.xs ? 1 : -1;
	cout << (cmp > 0 ? "Yuju" : cmp < 0 ? "Yerin" : "Shoot-off") << "\n";
	return 0;
}
