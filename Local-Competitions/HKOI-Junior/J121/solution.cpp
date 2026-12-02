// J121 Outstanding Integer: every digit after the first two is
// the unit digit of the product of the two preceding digits, so
// an outstanding integer is determined by its first two digits:
// exactly 9 of length 1 and 90 of each length >= 2. Count those
// <= x by summing whole lengths and, for the length of x,
// generating all 90 digit sequences and comparing strings.
// Bounds reach 10^100, so a and b are handled as strings.
#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

i64 countLE(const string& x) {
	if (x == "0") return 0;
	int L = (int)x.size();
	i64 total = 0;
	for (int l = 1; l < L; l++) total += (l == 1 ? 9 : 90);
	if (L == 1) {
		total += x[0] - '0';
		return total;
	}
	for (int d1 = 1; d1 <= 9; d1++) {
		for (int d2 = 0; d2 <= 9; d2++) {
			string t;
			t.push_back('0' + d1);
			t.push_back('0' + d2);
			for (int k = 2; k < L; k++)
				t.push_back('0' + ((t[k - 1] - '0') * (t[k - 2] - '0')) % 10);
			if (t <= x) total++;
		}
	}
	return total;
}

string minusOne(string a) {
	int i = (int)a.size() - 1;
	while (a[i] == '0') { a[i] = '9'; i--; }
	a[i]--;
	int p = 0;
	while (p + 1 < (int)a.size() && a[p] == '0') p++;
	return a.substr(p);
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	string a, b;
	if (!(cin >> a)) return 0;
	cin >> b;
	cout << countLE(b) - countLE(minusOne(a)) << "\n";
	return 0;
}
