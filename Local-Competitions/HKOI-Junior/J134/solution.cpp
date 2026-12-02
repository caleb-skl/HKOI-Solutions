// J134 Lucky Rainbow: a token [X, X+L] x [Y, Y+L] wins colour C
// iff it lies fully inside the target and every cell with
// positive-area overlap is C (not the white Z). Coordinates are
// real numbers, parsed as exact fractions from their decimal
// text. Grid lines are given top row first. One 2D prefix sum
// per colour answers the "all cells in the overlapped rectangle
// are C" test in O(1) per token.
#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

i64 floorDiv(i64 a, i64 b) { // b > 0
	if (b < 0) a = -a, b = -b;
	if (a >= 0) return a / b;
	return -((-a + b - 1) / b);
}
i64 ceilDiv(i64 a, i64 b) { return -floorDiv(-a, b); }

// parse a decimal string into (num, den) with den a power of 10
pair<i64, i64> parseFrac(const string& s) {
	bool neg = false;
	size_t i = 0;
	if (i < s.size() && (s[i] == '-' || s[i] == '+')) { neg = s[i] == '-'; i++; }
	i64 intpart = 0;
	while (i < s.size() && isdigit((unsigned char)s[i])) { intpart = intpart * 10 + (s[i] - '0'); i++; }
	i64 frac = 0, den = 1;
	if (i < s.size() && s[i] == '.') {
		i++;
		while (i < s.size() && isdigit((unsigned char)s[i])) {
			frac = frac * 10 + (s[i] - '0');
			den *= 10;
			i++;
		}
	}
	i64 num = intpart * den + frac;
	if (neg) num = -num;
	return {num, den};
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int W, H, P, R;
	i64 L;
	if (!(cin >> W >> H >> P >> R >> L)) return 0;
	vector<i64> prize(P);
	for (int i = 0; i < P; i++) cin >> prize[i];
	vector<string> rows(H);
	for (int i = 0; i < H; i++) cin >> rows[i];
	// cell colour id at (x, y), y from bottom; -1 = Z
	auto cellId = [&](int x, int y) -> int {
		char ch = rows[H - 1 - y][x];
		if (ch == 'Z') return -1;
		return ch - 'A';
	};
	// prefix sums per colour: pref[c][(y + 1) * (W + 1) + (x + 1)]
	vector<vector<int>> pref(P, vector<int>((H + 1) * (W + 1), 0));
	for (int c = 0; c < P; c++) {
		auto& pr = pref[c];
		for (int y = 0; y < H; y++) {
			int rowsum = 0;
			for (int x = 0; x < W; x++) {
				rowsum += (cellId(x, y) == c) ? 1 : 0;
				pr[(y + 1) * (W + 1) + (x + 1)] = pr[y * (W + 1) + (x + 1)] + rowsum;
			}
		}
	}
	auto rectCount = [&](int c, int x0, int y0, int x1, int y1) -> int {
		const auto& pr = pref[c];
		return pr[(y1 + 1) * (W + 1) + (x1 + 1)] - pr[y0 * (W + 1) + (x1 + 1)]
		     - pr[(y1 + 1) * (W + 1) + x0] + pr[y0 * (W + 1) + x0];
	};
	i64 total = 0;
	for (int i = 0; i < R; i++) {
		string xs, ys;
		cin >> xs >> ys;
		auto [xn, xd] = parseFrac(xs);
		auto [yn, yd] = parseFrac(ys);
		// fully in bounds?
		if (xn < 0 || yn < 0) continue;
		if (xn + L * xd > (i64)W * xd) continue;
		if (yn + L * yd > (i64)H * yd) continue;
		int ilo = (int)floorDiv(xn, xd);
		int ihi = (int)ceilDiv(xn + L * xd, xd) - 1;
		int jlo = (int)floorDiv(yn, yd);
		int jhi = (int)ceilDiv(yn + L * yd, yd) - 1;
		int c = cellId(ilo, jlo);
		if (c < 0) continue;
		i64 area = (i64)(ihi - ilo + 1) * (jhi - jlo + 1);
		if (rectCount(c, ilo, jlo, ihi, jhi) == area) total += prize[c];
	}
	cout << total << "\n";
	return 0;
}
