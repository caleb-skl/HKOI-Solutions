// PL16F Anniversaries
// Count the days d in [1, 2048] after Day 0 that are special:
// an anniversary of Day 0 (same month and day), a multiple
// of 100, Alice's birthday, or Bob's birthday (a day counted
// once even if several apply). Iterating actual calendar
// dates makes a 29 February birthday/anniversary simply not
// occur in non-leap years - the reading forced by Sample 2.
#include <bits/stdc++.h>
using namespace std;
// Howard Hinnant's civil calendar algorithms
static long long daysFromCivil(long long y, int m, int d) {
	y -= m <= 2;
	long long era = (y >= 0 ? y : y - 399) / 400;
	int yoe = int(y - era * 400);
	int doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
	int doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
	return era * 146097 + doe - 719468;
}
static tuple<long long, int, int> civilFromDays(long long z) {
	z += 719468;
	long long era = (z >= 0 ? z : z - 146096) / 146097;
	int doe = int(z - era * 146097);
	int yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
	long long y = yoe + era * 400;
	int doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
	int mp = (5 * doy + 2) / 153;
	int d = doy - (153 * mp + 2) / 5 + 1;
	int m = mp + (mp < 10 ? 3 : -9);
	return {y + (m <= 2), m, d};
}
static bool parseDMY(const string &s, int &d, int &m, long long &y) {
	if (sscanf(s.c_str(), "%d/%d/%lld", &d, &m, &y) != 3) return false;
	return true;
}
static bool parseDM(const string &s, int &d, int &m) {
	if (sscanf(s.c_str(), "%d/%d", &d, &m) != 2) return false;
	return true;
}
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	string s0, sa, sb;
	if (!(cin >> s0)) return 0;
	cin >> sa >> sb;
	int d0, m0, da, ma, db, mb;
	long long y0;
	parseDMY(s0, d0, m0, y0);
	parseDM(sa, da, ma);
	parseDM(sb, db, mb);
	long long base = daysFromCivil(y0, m0, d0);
	int ans = 0;
	for (int d = 1; d <= 2048; d++) {
		auto [y, m, dd] = civilFromDays(base + d);
		bool special = (d % 100 == 0)
			|| (m == m0 && dd == d0)
			|| (m == ma && dd == da)
			|| (m == mb && dd == db);
		if (special) ans++;
	}
	cout << ans << "\n";
	return 0;
}
