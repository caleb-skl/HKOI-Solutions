// J100 Enumeration (2010 Junior): print the numbers 1..N^2 in
// order, in rows of lengths 1, 2, ..., N, N - 1, ..., 1.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	int val = 1;
	for (int len = 1; len <= N; len++) {
		for (int j = 0; j < len; j++) {
			if (j) cout << ' ';
			cout << val++;
		}
		cout << "\n";
	}
	for (int len = N - 1; len >= 1; len--) {
		for (int j = 0; j < len; j++) {
			if (j) cout << ' ';
			cout << val++;
		}
		cout << "\n";
	}
	return 0;
}
