// NP2501 拼數 (number)
// Use every digit of s: a longer positive integer beats any
// shorter one, and among arrangements of the same digits the
// decreasing sort is largest (a non-zero digit exists, so the
// result never has a leading zero).
#include <bits/stdc++.h>
using namespace std;
int main() {
	if (!freopen("number.in", "r", stdin)) return 0;
	if (!freopen("number.out", "w", stdout)) return 0;
	string s;
	if (!(cin >> s)) return 0;
	int cnt[10] = {};
	for (char c : s) if ('0' <= c && c <= '9') cnt[c - '0']++;
	string out;
	for (int d = 9; d >= 0; d--) out.append(cnt[d], char('0' + d));
	cout << out << "\n";
	return 0;
}
