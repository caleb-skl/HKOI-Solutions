// J061 Expiry Date: add N days to a Gregorian date. Leap years
// are divisible by 4, except centuries not divisible by 400.
// Uses the standard days-from-civil / civil-from-days
// conversion, so any N works.
#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

// Howard Hinnant's algorithms (public domain style)
static i64 days_from_civil(i64 y, unsigned m, unsigned d) {
	y -= m <= 2;
	const i64 era = (y >= 0 ? y : y - 399) / 400;
	const unsigned yoe = (unsigned)(y - era * 400);
	const unsigned doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
	const unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
	return era * 146097 + (i64)doe - 719468;
}
static tuple<i64, unsigned, unsigned> civil_from_days(i64 z) {
	z += 719468;
	const i64 era = (z >= 0 ? z : z - 146096) / 146097;
	const unsigned doe = (unsigned)(z - era * 146097);
	const unsigned yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
	i64 y = (i64)yoe + era * 400;
	const unsigned doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
	const unsigned mp = (5 * doy + 2) / 153;
	const unsigned d = doy - (153 * mp + 2) / 5 + 1;
	const unsigned m = mp + (mp < 10 ? 3 : -9);
	y += m <= 2;
	return {y, m, d};
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long day, year;
	string mon;
	if (!(cin >> day >> mon >> year)) return 0;
	i64 N;
	cin >> N;
	static const char* names[12] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
									"Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
	int m = 0;
	for (int i = 0; i < 12; i++) if (mon == names[i]) m = i + 1;
	i64 z = days_from_civil(year, m, (unsigned)day) + N;
	auto [y2, m2, d2] = civil_from_days(z);
	cout << d2 << ' ' << names[m2 - 1] << ' ' << y2 << "\n";
	return 0;
}
