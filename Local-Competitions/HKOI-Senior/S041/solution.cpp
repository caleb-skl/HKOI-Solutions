// S041 Credit Card
// Positions are counted from the right (units = position 1), as
// pinned by the statement's worked example. The number is valid
// iff (sum of even-position digits) - (sum of odd-position digits)
// is divisible by 11. The check digit d sits at position 1 (odd);
// try all ten digits directly.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	string s;
	if (!(cin >> N)) return 0;
	cin >> s;
	for (int d = 0; d <= 9; d++) {
		string full = s + char('0' + d);
		long long odd = 0, even = 0;
		int L = (int)full.size();
		for (int i = 0; i < L; i++) {
			int pos = L - i; // position from the right, 1-based
			if (pos % 2 == 1) odd += full[i] - '0';
			else even += full[i] - '0';
		}
		if ((even - odd) % 11 == 0) {
			cout << d << "\n";
			return 0;
		}
	}
	cout << -1 << "\n";
	return 0;
}
