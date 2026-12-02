// PL17D Distribution of Days
// The Gregorian calendar repeats every 400 years (146097 days
// = 20871 whole weeks), so the weekday of a fixed date depends
// only on the year mod 400. For each of the 366 valid dates,
// precompute its weekday over one 400-year cycle (years
// 2000..2399; -1 for 29 Feb in non-leap years) with prefix
// counts per weekday. A query (S, E, M, D) is then
// (full cycles) x (cycle totals) + a remainder of < 400 years
// read off the prefix counts at offset (S - 2000) mod 400.
// Weekdays come from the days-from-civil formula, anchored so
// that 1 Jan 2000 (a Saturday) checks out.
#include <bits/stdc++.h>
using namespace std;
static long long daysFromCivil(long long y, int m, int d) {
	y -= m <= 2;
	long long era = (y >= 0 ? y : y - 399) / 400;
	long long yoe = y - era * 400;                       // [0, 399]
	long long doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
	long long doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
	return era * 146097 + doe - 719468;                  // days since 1970-01-01
}
static int weekdayOf(long long y, int m, int d) {        // 0 = Sunday
	long long z = daysFromCivil(y, m, d);
	long long w = (z + 4) % 7;                             // 1970-01-01 = Thursday
	if (w < 0) w += 7;
	return (int)w;
}
static bool leap(long long y) {
	return y % 400 == 0 || (y % 4 == 0 && y % 100 != 0);
}
static bool validDate(long long y, int m, int d) {
	static const int dm[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	if (m == 2 && d == 29) return leap(y);
	return d <= dm[m];
}
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	// pref[dateIdx][i][w] = counts over the first i years of the cycle
	static int pref[367][401][7];
	static int cycTot[367][7];
	vector<pair<int, int>> dates; // (M, D)
	for (int m = 1; m <= 12; m++) {
		static const int dm[13] = {0, 31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
		for (int d = 1; d <= dm[m]; d++) dates.push_back({m, d});
	}
	for (size_t idx = 0; idx < dates.size(); idx++) {
		int m = dates[idx].first, d = dates[idx].second;
		for (int i = 0; i < 400; i++) {
			for (int w = 0; w < 7; w++) pref[idx][i + 1][w] = pref[idx][i][w];
			long long y = 2000 + i;
			if (validDate(y, m, d)) pref[idx][i + 1][weekdayOf(y, m, d)]++;
		}
		for (int w = 0; w < 7; w++) cycTot[idx][w] = pref[idx][400][w];
	}
	int Q;
	if (!(cin >> Q)) return 0;
	while (Q--) {
		long long S, E;
		int M, D;
		cin >> S >> E >> M >> D;
		int idx = -1;
		for (size_t i = 0; i < dates.size(); i++)
			if (dates[i].first == M && dates[i].second == D) { idx = (int)i; break; }
		long long years = E - S + 1;
		long long cycles = years / 400;
		int rem = (int)(years % 400);
		int off = (int)((S - 2000) % 400);
		if (off < 0) off += 400;
		long long ans[7];
		for (int w = 0; w < 7; w++) {
			long long c = cycles * cycTot[idx][w];
			int end = off + rem;
			if (end <= 400) c += pref[idx][end][w] - pref[idx][off][w];
			else c += (pref[idx][400][w] - pref[idx][off][w]) + pref[idx][end - 400][w];
			ans[w] = c;
		}
		for (int w = 0; w < 7; w++) {
			if (w) cout << ' ';
			cout << ans[w];
		}
		cout << "\n";
	}
	return 0;
}
