// J234 Rotating Needle: needle i's absolute angle after t seconds is
// (S_1 + ... + S_i) * t / 10 degrees, so the head of the last needle
// is the sum of the unit vectors (sin, cos) at those angles. Angles
// repeat with period 3600 (in tenths of a degree), and (a * t) mod
// 3600 depends only on t mod 3600: group the needles by
// a = (prefix sum of S) mod 3600, precompute the answer for all 3600
// time residues, then answer each query in O(1).
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, Q;
	if (!(cin >> N >> Q)) return 0;
	vector<long long> cnt(3600, 0);
	long long pre = 0;
	for (int i = 0; i < N; i++) {
		long long s;
		cin >> s;
		pre = (pre + s) % 3600;
		cnt[(size_t)pre]++;
	}
	const double PI = acos(-1.0);
	vector<double> sx(3600), sy(3600);
	for (int d = 0; d < 3600; d++) {
		double ang = PI * d / 1800.0; // d tenths of a degree
		sx[d] = sin(ang);
		sy[d] = cos(ang);
	}
	vector<double> ansX(3600, 0.0), ansY(3600, 0.0);
	for (int t = 0; t < 3600; t++) {
		double X = 0, Y = 0;
		for (int a = 0; a < 3600; a++) if (cnt[a]) {
			int idx = (int)((a * (long long)t) % 3600);
			X += cnt[a] * sx[idx];
			Y += cnt[a] * sy[idx];
		}
		ansX[t] = X;
		ansY[t] = Y;
	}
	cout.setf(ios::fixed);
	cout << setprecision(6);
	for (int i = 0; i < Q; i++) {
		long long T;
		cin >> T;
		int t = (int)(T % 3600);
		cout << ansX[t] + 1e-12 << ' ' << ansY[t] + 1e-12 << "\n"; // tiny offset avoids "-0.000000"
	}
	return 0;
}
