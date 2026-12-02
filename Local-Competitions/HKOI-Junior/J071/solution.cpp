// J071 Zoo Planning: the zoo is a rectangular block of unit
// squares containing exactly one cross. As the statement's
// figure shows, the block around a cross extends up to (but not
// including) the neighbouring road strips, or to the city
// boundary: for a cross at (x, y) the width is
// (next distinct road X) - (previous distinct road X) - 1 with
// sentinels 0 and W + 1, and the height is the same expression
// in Y with H. The answer is the largest width*height over the
// given crosses.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long W, H;
	int K;
	if (!(cin >> W >> H >> K)) return 0;
	vector<long long> xs, ys;
	vector<pair<long long, long long>> pts(K);
	for (int i = 0; i < K; i++) {
		cin >> pts[i].first >> pts[i].second;
		xs.push_back(pts[i].first);
		ys.push_back(pts[i].second);
	}
	sort(xs.begin(), xs.end());
	xs.erase(unique(xs.begin(), xs.end()), xs.end());
	sort(ys.begin(), ys.end());
	ys.erase(unique(ys.begin(), ys.end()), ys.end());
	auto span = [&](const vector<long long>& v, long long at, long long limit) {
		int i = lower_bound(v.begin(), v.end(), at) - v.begin();
		long long prev = (i == 0) ? 0 : v[i - 1];
		long long next = (i + 1 == (int)v.size()) ? limit + 1 : v[i + 1];
		return next - prev - 1;
	};
	long long ans = 0;
	for (auto& p : pts) {
		long long w = span(xs, p.first, W);
		long long h = span(ys, p.second, H);
		ans = max(ans, w * h);
	}
	cout << ans << "\n";
	return 0;
}
