// J140 Enumeration: N lines; line i starts with i^2 and each
// following integer is i greater than the one on its left.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	for (int i = 1; i <= N; i++) {
		long long v = 1LL * i * i;
		for (int j = 0; j < N; j++) {
			if (j) { cout << ' '; v += i; }
			cout << v;
		}
		cout << "\n";
	}
	return 0;
}
