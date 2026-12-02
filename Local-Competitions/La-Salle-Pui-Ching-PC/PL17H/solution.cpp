// PL17H Hit!
// Find a point in the intersection of N discs, or report No.
// f(p) = max_i (dist(p, c_i) - r_i) is convex; the
// intersection is nonempty iff min f <= 0. Start from the
// centre of the smallest disc and repeatedly move the
// candidate to the closest point of the currently most
// violated disc (the projection of p onto that disc); each
// move strictly reduces the distance to every common point,
// so the worst violation shrinks steadily. The best point
// seen is kept; if its violation reaches <= 0 it is inside
// all discs (the judge tolerates 1e-5).
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	vector<double> x(N), y(N), r(N);
	int start = 0;
	for (int i = 0; i < N; i++) {
		cin >> x[i] >> y[i] >> r[i]; // integers per the statement; read as double
		if (r[i] < r[start]) start = i;
	}
	double px = x[start], py = y[start];
	double bestViol = 1e300, bx = px, by = py;
	for (int iter = 0; iter < 400; iter++) {
		int worst = -1;
		double worstV = -1e300;
		for (int i = 0; i < N; i++) {
			double d = hypot(px - x[i], py - y[i]);
			double v = d - r[i];
			if (v > worstV) { worstV = v; worst = i; }
		}
		if (worstV < bestViol) { bestViol = worstV; bx = px; by = py; }
		if (worstV <= 0) break;
		double dx = x[worst] - px, dy = y[worst] - py;
		double d = hypot(dx, dy);
		if (d == 0) break; // p is the centre of the worst disc yet outside it: impossible
		double move = worstV; // land on the worst disc's boundary
		px += dx / d * move;
		py += dy / d * move;
	}
	if (bestViol <= 1e-9) {
		cout.setf(ios::fixed);
		cout << setprecision(10) << bx << ' ' << by << "\n";
	} else {
		cout << "No\n";
	}
	return 0;
}
