// G256 Smart Reservoir
// Each event acts on the level d as d -> d + a (change) or
// d -> min(d, 0) (gate open). Functions of the form
// f(X) = min(X + s, c) are closed under both operations:
// a change sends (s, c) to (s + a, c + a), and a gate event
// sends c to min(c, 0). So one pass over the events yields
// (s, c), and every scenario is answered in O(1).
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, Q;
	if (!(cin >> N >> Q)) return 0;
	const long long INF = (long long)4e18;
	long long s = 0, c = INF;
	for (int i = 0; i < N; i++) {
		long long a; cin >> a;
		if (a == 0) c = min(c, 0LL);
		else { s += a; if (c != INF) c += a; }
	}
	for (int i = 0; i < Q; i++) {
		long long X; cin >> X;
		cout << min(X + s, c) << "\n";
	}
	return 0;
}
