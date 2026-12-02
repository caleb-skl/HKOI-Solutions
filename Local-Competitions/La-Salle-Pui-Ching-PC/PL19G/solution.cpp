// PL19G - Guessing Game
// W is uniform on 1..100. For a candidate Z (distinct from
// X and Y), count the W for which Z is strictly closest:
// |W - Z| < |W - X| and |W - Z| < |W - Y|. Output any Z
// attaining the maximum count; brute force over the at
// most 98 candidates and 100 values of W.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int X, Y;
	if (!(cin >> X >> Y)) return 0;
	int bestZ = -1, bestCnt = -1;
	for (int Z = 1; Z <= 100; Z++) {
		if (Z == X || Z == Y) continue;
		int cnt = 0;
		for (int W = 1; W <= 100; W++) {
			int dz = abs(W - Z), dx = abs(W - X), dy = abs(W - Y);
			if (dz < dx && dz < dy) cnt++;
		}
		if (cnt > bestCnt) { bestCnt = cnt; bestZ = Z; }
	}
	cout << bestZ << "\n";
	return 0;
}
