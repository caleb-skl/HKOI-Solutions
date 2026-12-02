// J261 Cubic Date: the four digits may be arranged in any order (the
// samples confirm this: 1 1 2 3 -> 12-31 and 0 2 2 9 -> 09-22 use the
// digits as a multiset). Find a permutation forming a valid 2026 date.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	vector<int> d(4);
	for (int i = 0; i < 4; i++) if (!(cin >> d[i])) return 0;
	const int daysInMonth[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	sort(d.begin(), d.end());
	do {
		int mm = d[0] * 10 + d[1], dd = d[2] * 10 + d[3];
		if (mm >= 1 && mm <= 12 && dd >= 1 && dd <= daysInMonth[mm]) {
			cout << "Yes\n";
			cout << char('0' + d[0]) << char('0' + d[1]) << '-' << char('0' + d[2]) << char('0' + d[3]) << "\n";
			return 0;
		}
	} while (next_permutation(d.begin(), d.end()));
	cout << "No\n";
	return 0;
}
