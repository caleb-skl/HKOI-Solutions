// PL16X Multiple of 3
// N has up to 101 digits: use the digit-sum rule.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	string s;
	if (!(cin >> s)) return 0;
	long long sum = 0;
	for (char c : s) if (isdigit((unsigned char)c)) sum += c - '0';
	cout << (sum % 3 == 0 ? "Yes" : "No") << "\n";
	return 0;
}
