// S122 Toothpicks
// The answer is the number of distinct unit edges of the union of the
// unit squares in the rectangles. One w x h rectangle contributes
// 2*w*h + w + h edges (its interior grid lines plus its boundary).
// A boundary segment shared by two rectangles is counted twice in
// that sum but is a single interior edge of the union, so subtract
// the total touching length between rectangle pairs once.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	vector<long long> x1(N), y1(N), x2(N), y2(N);
	for (int i = 0; i < N; i++) cin >> x1[i] >> y1[i] >> x2[i] >> y2[i];
	__int128 ans = 0;
	for (int i = 0; i < N; i++) {
		long long w = x2[i] - x1[i], h = y2[i] - y1[i];
		ans += (__int128)2 * w * h + w + h;
	}
	for (int i = 0; i < N; i++) {
		for (int j = i + 1; j < N; j++) {
			// shared vertical edge: x2_i == x1_j or x1_i == x2_j
			if (x2[i] == x1[j] || x1[i] == x2[j]) {
				long long ov = min(y2[i], y2[j]) - max(y1[i], y1[j]);
				if (ov > 0) ans -= ov;
			}
			// shared horizontal edge
			if (y2[i] == y1[j] || y1[i] == y2[j]) {
				long long ov = min(x2[i], x2[j]) - max(x1[i], x1[j]);
				if (ov > 0) ans -= ov;
			}
		}
	}
	long long out = (long long)ans;
	cout << out << "\n";
	return 0;
}
