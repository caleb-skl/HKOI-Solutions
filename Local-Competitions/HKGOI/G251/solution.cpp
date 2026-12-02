// G251 Diploma Checker
// Six subjects graded 1..7, plus TOK grade X and EE grade Y
// (letters A..E). The student fails iff X or Y is E, or any
// subject grade is exactly 1, or the total score (sum of the
// six grades plus the core points from the TOK/EE table) is
// less than 24. On a pass, print the total score as well.
// Core points table (rows X, columns Y; -1 = failing cell):
//   A:  3  3  2  2  -1
//   B:  3  2  2  1  -1
//   C:  2  2  1  0  -1
//   D:  2  1  0  0  -1
//   E: -1 -1 -1 -1  -1
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	const int pts[5][5] = {
		{3, 3, 2, 2, -1},
		{3, 2, 2, 1, -1},
		{2, 2, 1, 0, -1},
		{2, 1, 0, 0, -1},
		{-1, -1, -1, -1, -1}};
	long long sum = 0;
	bool hasOne = false;
	for (int i = 0; i < 6; i++) {
		long long a;
		if (!(cin >> a)) return 0;
		sum += a;
		if (a == 1) hasOne = true;
	}
	char xc, yc;
	cin >> xc >> yc;
	int x = xc - 'A', y = yc - 'A';
	bool fail = hasOne || x < 0 || x > 4 || y < 0 || y > 4 ||
	            pts[x][y] < 0 || sum + pts[x][y] < 24;
	if (fail) {
		cout << "Fail\n";
	} else {
		cout << "Pass\n" << sum + pts[x][y] << "\n";
	}
	return 0;
}
