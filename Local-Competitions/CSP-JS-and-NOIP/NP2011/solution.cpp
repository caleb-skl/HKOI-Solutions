// NP2011 - Julian Day
// r = 0 is 1 Jan 4713 BC (Julian calendar). JDN 2299160 is
// 4 Oct 1582 (Julian), the last Julian day; JDN 2299161 is
// 15 Oct 1582 (Gregorian); 5-14 Oct 1582 do not exist. Astronomical
// year numbering is used internally (year 0 = 1 BC,
// negative years = BC), in which the Julian leap rule is
// simply year % 4 == 0 (1 BC, 5 BC, 9 BC, ... are leap).
// Conversions use March-based era arithmetic (Hinnant's
// algorithms, adapted to the Julian 4-year era and to the
// Gregorian 400-year era with the JDN anchor 2440588 =
// 1 Jan 1970).
#include <bits/stdc++.h>
using namespace std;
using int64 = long long;

static int64 floordiv(int64 a, int64 b) { // b > 0
	return a >= 0 ? a / b : -((-a + b - 1) / b);
}

// JDN -> Julian calendar date (astronomical year y)
static void julianFromJDN(int64 r, int64& y, int& m, int& d) {
	int64 z = r - 1721118; // days since era-aligned epoch
	int64 era = floordiv(z, 1461);
	int64 doe = z - era * 1461;              // [0, 1460]
	int64 yoe = min(doe / 365, (int64)3);    // [0, 3]
	int64 doy = doe - yoe * 365;             // [0, 365]
	int64 mp = (5 * doy + 2) / 153;          // [0, 11]
	d = (int)(doy - (153 * mp + 2) / 5 + 1);
	m = (int)(mp + (mp < 10 ? 3 : -9));
	y = era * 4 + yoe + (m <= 2 ? 1 : 0);
}

// JDN -> Gregorian calendar date (astronomical year y)
static void gregorianFromJDN(int64 r, int64& y, int& m, int& d) {
	int64 z = r - 2440588 + 719468; // days since 0000-03-01 era epoch
	int64 era = floordiv(z, 146097);
	int64 doe = z - era * 146097;            // [0, 146096]
	int64 yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365; // [0, 399]
	int64 doy = doe - (365 * yoe + yoe / 4 - yoe / 100); // [0, 365]
	int64 mp = (5 * doy + 2) / 153;          // [0, 11]
	d = (int)(doy - (153 * mp + 2) / 5 + 1);
	m = (int)(mp + (mp < 10 ? 3 : -9));
	y = yoe + era * 400 + (m <= 2 ? 1 : 0);
}

int main() {
	if (!freopen("julian.in", "r", stdin)) return 0;
	if (!freopen("julian.out", "w", stdout)) return 0;
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int Q;
	if (!(cin >> Q)) return 0;
	const int64 GREG_START = 2299161; // 15 Oct 1582
	while (Q--) {
		int64 r;
		cin >> r;
		int64 y;
		int m, d;
		if (r < GREG_START) julianFromJDN(r, y, m, d);
		else gregorianFromJDN(r, y, m, d);
		if (y > 0) cout << d << ' ' << m << ' ' << y << '\n';
		else cout << d << ' ' << m << ' ' << (1 - y) << " BC\n";
	}
	return 0;
}
