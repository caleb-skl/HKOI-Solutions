// PL17K Knights
// The closure fills the whole grid iff the initial set
// contains all four corner cells. Sufficiency: corners
// fill rows 1 and N and columns 1 and M completely, then
// every row has knights in columns 1 and M and fills too.
// Necessity: a corner cell can never be produced by the
// rule (nothing lies beyond it in its row or column, so
// it is never strictly between two knights), so each
// missing corner must be added by hand. Degenerate grids
// (1 x M, N x 1, 1 x 1) follow the same rule with the
// set of distinct corner cells. Hence the answer is the
// number of corner cells not already occupied.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, M, K;
	if (!(cin >> N >> M >> K)) return 0;
	set<pair<int, int>> occ;
	for (int i = 0; i < K; i++) {
		int x, y; cin >> x >> y;
		occ.insert({x, y});
	}
	set<pair<int, int>> corners = {{1, 1}, {1, M}, {N, 1}, {N, M}};
	int missing = 0;
	for (auto &c : corners)
		if (!occ.count(c)) missing++;
	cout << missing << "\n";
	return 0;
}
