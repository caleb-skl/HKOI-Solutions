// PL22D - Delivery
// For a connected graph, radius Y <= diameter X <= 2Y is
// necessary (triangle inequality through a centre). It is
// also sufficient: take a cycle of length 2Y (every vertex
// has eccentricity Y within the cycle) and attach a path of
// length X - Y to one cycle vertex c. The path end is at
// distance (X - Y) + Y = X from c's antipode, so the
// diameter is X; c has eccentricity max(Y, X - Y) = Y, and
// every other vertex has eccentricity >= Y, so the radius
// is Y. The single edge handles X = Y = 1.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int X, Y;
	if (!(cin >> X >> Y)) return 0;
	if (Y > X || X > 2 * Y) {
		cout << -1 << '\n';
		return 0;
	}
	if (X == 1 && Y == 1) {
		cout << "2 1\n1 2\n";
		return 0;
	}
	if (Y == 1 && X == 2) { // a path of 3 vertices: diameter 2, radius 1
		cout << "3 2\n1 2\n2 3\n";
		return 0;
	}
	// cycle vertices 1..2Y, path vertices 2Y+1 .. 2Y+(X-Y)
	int cyc = 2 * Y;
	int extra = X - Y;
	int N = cyc + extra;
	vector<pair<int, int>> edges;
	for (int i = 1; i < cyc; i++) edges.push_back({i, i + 1});
	edges.push_back({cyc, 1});
	int prev = 1; // attach the path at cycle vertex 1
	for (int i = 1; i <= extra; i++) {
		edges.push_back({prev, cyc + i});
		prev = cyc + i;
	}
	cout << N << ' ' << edges.size() << '\n';
	for (auto& e : edges) cout << e.first << ' ' << e.second << '\n';
	return 0;
}
