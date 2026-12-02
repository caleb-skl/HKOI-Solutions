// NP2301 小蘋果 (apple)
// Total days: iterate m -> m - ceil(m/3).
// Day apple n falls: track its position p; while
// p % 3 != 1 it survives and moves to
// p - floor((p + 1) / 3); count the days.
#include <bits/stdc++.h>
using namespace std;
int main() {
	if (!freopen("apple.in", "r", stdin)) return 0;
	if (!freopen("apple.out", "w", stdout)) return 0;
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long n;
	if (!(cin >> n)) return 0;
	long long m = n, days = 0;
	while (m > 0) {
		m -= (m + 2) / 3;
		days++;
	}
	long long p = n, day = 1;
	while (p % 3 != 1) {
		p -= (p + 1) / 3;
		day++;
	}
	cout << days << ' ' << day << "\n";
	return 0;
}
