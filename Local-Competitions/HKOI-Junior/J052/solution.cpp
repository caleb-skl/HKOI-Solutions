// J052 Whirlpool: the flow follows the standard square spiral
// from (1,1). The spiral index of a cell is computed in O(1):
// its ring is k = min(x, y, N+1-x, N+1-y); the ring is the
// border of the square from (k,k) to (N+1-k, N+1-k) with side
// s = N - 2(k-1); the cells before the ring number N^2 - s^2,
// and the offset inside the ring depends on which side the
// cell is on (top row left-to-right, right column downwards,
// bottom row right-to-left, left column upwards). The answer
// is the obstacle with the smallest index.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	ll N;
	if (!(cin >> N)) return 0;
	int M;
	cin >> M;
	ll best = LLONG_MAX, bx = -1, by = -1;
	for (int i = 0; i < M; i++) {
		ll x, y;
		cin >> x >> y;
		ll k = min(min(x, y), min(N + 1 - x, N + 1 - y));
		ll s = N - 2 * (k - 1);
		ll before = N * N - s * s;
		ll off;
		if (x == k) off = y - k;                                   // top row
		else if (y == N + 1 - k) off = (s - 1) + (x - k);          // right column
		else if (x == N + 1 - k) off = 2 * (s - 1) + (N + 1 - k - y); // bottom row
		else off = 3 * (s - 1) + (N + 1 - k - x);                  // left column
		ll idx = before + off;
		if (idx < best) {
			best = idx;
			bx = x;
			by = y;
		}
	}
	cout << bx << ' ' << by << "\n";
	return 0;
}
