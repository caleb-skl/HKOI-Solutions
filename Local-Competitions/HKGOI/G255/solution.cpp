// G255 Gerrymandering
// Districts form a dyadic partition of [1, N] (N a power of 2).
// For each segment-tree node let best be the maximum score
// inside its interval. Taking the whole interval scores its
// full length when it is won (supporters * 2 >= length), which
// is the absolute maximum for the interval, so
// best(node) = max(win ? len : 0, best(L) + best(R)) and a won
// node is never split in an optimal partition. A bottom-up
// pass computes best; a top-down pass re-emits the districts:
// take the node when it attains its best by being taken whole,
// otherwise recurse into the children.
#include <bits/stdc++.h>
using namespace std;
static int N;
static vector<int> pref;
static vector<int> best;
static vector<pair<int, int>> districts;
static int sumWin(int node, int l, int r) {
	int s = pref[r] - pref[l - 1];
	return 2 * s >= (r - l + 1) ? (r - l + 1) : 0;
}
static int solve(int node, int l, int r) {
	if (l == r) {
		best[node] = sumWin(node, l, r);
		return best[node];
	}
	int m = (l + r - 1) / 2;
	int sub = solve(node * 2, l, m) + solve(node * 2 + 1, m + 1, r);
	best[node] = max(sumWin(node, l, r), sub);
	return best[node];
}
static void emit(int node, int l, int r) {
	if (l == r || best[node] == sumWin(node, l, r)) {
		districts.push_back({l, r});
		return;
	}
	int m = (l + r - 1) / 2;
	emit(node * 2, l, m);
	emit(node * 2 + 1, m + 1, r);
}
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!(cin >> N)) return 0;
	pref.assign(N + 1, 0);
	for (int i = 1; i <= N; i++) {
		int a; cin >> a;
		pref[i] = pref[i - 1] + a;
	}
	best.assign(4 * N + 4, 0);
	int ans = solve(1, 1, N);
	emit(1, 1, N);
	cout << ans << "\n" << districts.size() << "\n";
	for (auto &d : districts) cout << d.first << ' ' << d.second << "\n";
	return 0;
}
