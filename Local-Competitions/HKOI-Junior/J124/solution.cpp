// J124 Penicillin: each staphylococcus colony is the square
// [x - t, x + t] x [y - t, y + t] clipped to the plate
// [0, P] x [0, Q]; the penicillin square
// [h - s t, h + s t] x [k - s t, k + s t] kills its intersection
// with each colony. Colonies are scored independently --
// overlaps between colonies are counted repeatedly -- so the
// answer is the sum over colonies of (clipped area - overlap).
#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	i64 P, Q, s;
	if (!(cin >> N >> P >> Q >> s)) return 0;
	vector<i64> xs(N), ys(N);
	for (int i = 0; i < N; i++) cin >> xs[i] >> ys[i];
	i64 h, k, t;
	cin >> h >> k >> t;
	i64 st = s * t;
	i64 px0 = h - st, px1 = h + st, py0 = k - st, py1 = k + st;
	i64 total = 0;
	for (int i = 0; i < N; i++) {
		i64 x0 = max<i64>(0, xs[i] - t), x1 = min(P, xs[i] + t);
		i64 y0 = max<i64>(0, ys[i] - t), y1 = min(Q, ys[i] + t);
		i64 area = max<i64>(0, x1 - x0) * max<i64>(0, y1 - y0);
		i64 ox0 = max(x0, px0), ox1 = min(x1, px1);
		i64 oy0 = max(y0, py0), oy1 = min(y1, py1);
		i64 over = max<i64>(0, ox1 - ox0) * max<i64>(0, oy1 - oy0);
		total += area - over;
	}
	cout << total << "\n";
	return 0;
}
