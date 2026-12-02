// J150 Enumeration: N lines of N integers; the first value is 1,
// each step to the right adds 4, and each new line starts with the
// last value of the line above.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	long long v = 1;
	for (int r = 0; r < N; r++) {
		for (int c = 0; c < N; c++) {
			if (c) { cout << ' '; v += 4; }
			cout << v;
		}
		cout << "\n";
	}
	return 0;
}
