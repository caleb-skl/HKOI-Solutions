// J112 Housekeeper: rooms are non-overlapping segments given
// left to right; neighbouring rooms share an end-point, which
// only happens for consecutive rooms that touch, so the rooms
// split into paths. On a path of length L, h >= 1 housekeepers
// cover at most min(L, 3h) rooms (each housekeeper covers itself
// and its two neighbours), so the guest count is
// g(L, h) = min(L - h, 2h), and g(L, 0) = 0. g is concave in h,
// so distributing the M housekeepers one at a time to the path
// with the largest marginal gain (max-heap) is optimal; all M
// must be placed, even where the marginal gain turns negative.
#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

i64 g(i64 L, i64 h) {
	if (h == 0) return 0;
	return min(L - h, 2 * h);
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	i64 M;
	if (!(cin >> N >> M)) return 0;
	vector<i64> A(N), B(N);
	for (int i = 0; i < N; i++) cin >> A[i] >> B[i];
	vector<i64> comp;
	i64 len = 1;
	for (int i = 1; i < N; i++) {
		if (B[i - 1] == A[i]) len++;
		else { comp.push_back(len); len = 1; }
	}
	comp.push_back(len);
	struct Node {
		i64 delta, L, h;
		bool operator<(Node const& o) const { return delta < o.delta; }
	};
	priority_queue<Node> pq;
	for (i64 L : comp) pq.push({g(L, 1) - g(L, 0), L, 0});
	i64 guests = 0;
	for (i64 placed = 0; placed < M; placed++) {
		Node cur = pq.top();
		pq.pop();
		guests += cur.delta;
		cur.h++;
		cur.delta = (cur.h < cur.L) ? g(cur.L, cur.h + 1) - g(cur.L, cur.h) : LLONG_MIN / 4;
		pq.push(cur);
	}
	cout << guests << "\n";
	return 0;
}
