// G262 Removing Letters
// Exactly three strings; the goal is that all three end with the
// same multiset of letters ("beautiful"). One operation picks a
// letter and two of the strings and deletes that letter from
// both. Letters are independent. For a letter with counts
// (n1, n2, n3): a string's final count is either its original
// count (never chosen) or 0 (chosen at least once), so a
// positive common final count is possible only when
// n1 = n2 = n3 already (0 operations). Otherwise every string
// containing the letter must be zeroed; one operation zeroes
// two strings, so the cost is 1 if one or two strings contain
// the letter and 2 if all three do. Sum over the 26 letters.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long cnt[3][26] = {};
	string s;
	for (int i = 0; i < 3; i++) {
		if (!(cin >> s)) return 0;
		for (char ch : s) cnt[i][ch - 'A']++;
	}
	long long ans = 0;
	for (int c = 0; c < 26; c++) {
		long long n1 = cnt[0][c], n2 = cnt[1][c], n3 = cnt[2][c];
		if (n1 == n2 && n2 == n3) continue;
		int k = (n1 > 0) + (n2 > 0) + (n3 > 0);
		ans += (k == 3 ? 2 : 1);
	}
	cout << ans << "\n";
	return 0;
}
