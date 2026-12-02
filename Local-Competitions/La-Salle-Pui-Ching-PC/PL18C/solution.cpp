// PL18C Consecutive Numbers
// X is a sum of >= 2 consecutive positive integers iff
// X has an odd divisor > 1, i.e. iff X is not a power
// of two.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int Q;
	if (!(cin >> Q)) return 0;
	while (Q--) {
		long long X;
		cin >> X;
		bool powerOfTwo = (X & (X - 1)) == 0;
		cout << (powerOfTwo ? "No" : "Yes") << "\n";
	}
	return 0;
}
