// PL19K - Kth number in Byteland
// The k-th smallest non-negative palindrome with an odd
// number of digits. Lengths 1, 3, 5, ... contribute
// 10, 90, 900, ... palindromes (length 2j+1 >= 3 has
// 9 * 10^j). A palindrome of length 2j+1 is determined by
// its first j+1 digits P (10^j <= P < 10^(j+1)); it is P
// followed by the reverse of the first j digits of P.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long k;
	if (!(cin >> k)) return 0;
	if (k <= 10) {
		cout << (k - 1) << "\n";
		return 0;
	}
	k -= 10;
	long long cnt = 90; // palindromes of the current length
	int j = 1;          // current length is 2j + 1
	while (k > cnt) {
		k -= cnt;
		cnt *= 10;
		j++;
	}
	long long P = 1;
	for (int i = 0; i < j; i++) P *= 10;
	P += k - 1; // first j+1 digits
	string s = to_string(P);
	string out = s;
	for (int i = j - 1; i >= 0; i--) out += s[i];
	cout << out << "\n";
	return 0;
}
