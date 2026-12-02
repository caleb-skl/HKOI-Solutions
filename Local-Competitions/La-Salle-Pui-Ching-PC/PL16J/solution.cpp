// PL16J Posters
// Bob's rectangle avoids Alex's iff it lies entirely in
// one of the four strips (left / right / top / bottom),
// so with Alex at (x, y): Bob fits iff (x >= w_b and
// H >= h_b) or (W - x - w_a >= w_b and H >= h_b) or
// (y >= h_b and W >= w_b) or (H - y - h_a >= h_b and
// W >= w_b).
// Plan A: push Alex flush to a side: possible iff
// (H >= h_b and W - w_a >= w_b) or (W >= w_b and
// H - h_a >= h_b).
// Plan B (when Bob fits the board at all): block both
// axes — x must satisfy x < w_b and W - x - w_a < w_b,
// feasible iff W < w_a + 2 w_b; similarly the y axis
// needs H < h_a + 2 h_b. Both must hold.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long H, W, ha, wa, hb, wb;
	if (!(cin >> H >> W)) return 0;
	cin >> ha >> wa;
	cin >> hb >> wb;
	bool alexFits = (ha <= H && wa <= W);
	bool planA = false, planB = false;
	if (alexFits) {
		planA = (H >= hb && W - wa >= wb) || (W >= wb && H - ha >= hb);
		if (hb > H || wb > W) planB = true; // Bob can never fit anyway
		else planB = (W < wa + 2 * wb) && (H < ha + 2 * hb);
	}
	cout << (planA ? "Yes" : "No") << "\n" << (planB ? "Yes" : "No") << "\n";
	return 0;
}
