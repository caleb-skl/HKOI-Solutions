// J194 Graffiti: for i < N a brick is black iff both bricks below
// it are black (the two harmony rules are exactly this equivalence),
// so inductively (i, j) is black iff its whole descendant interval
// [j, j + N - i] on the last row is black. The wall is therefore
// determined by its last row, and the total number of black bricks
// is the sum over maximal black runs of length l in the last row of
// the triangular number l(l + 1)/2. Alice's brick (x, y) forces the
// last-row interval [y, y + N - x] to be black; since merging runs
// only increases the convex cost, Bob blacks exactly the forced
// set. The answer is that triangular sum minus K.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long N;
	int K;
	if (!(cin >> N >> K)) return 0;
	vector<pair<long long, long long>> iv;
	for (int i = 0; i < K; i++) {
		long long x, y;
		cin >> x >> y;
		iv.push_back({y, y + (N - x)});
	}
	sort(iv.begin(), iv.end());
	__int128 total = 0;
	long long cs = -1, ce = -1;
	auto flush = [&]() {
		if (cs < 0) return;
		__int128 l = ce - cs + 1;
		total += l * (l + 1) / 2;
	};
	for (auto& p : iv) {
		if (cs < 0) { cs = p.first; ce = p.second; }
		else if (p.first <= ce + 1) { ce = max(ce, p.second); }
		else { flush(); cs = p.first; ce = p.second; }
	}
	flush();
	long long ans = (long long)(total - K);
	cout << ans << "\n";
	return 0;
}
