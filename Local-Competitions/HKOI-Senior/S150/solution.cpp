// S150 Enumeration
// Line i (1-indexed) ends in 1 and each step to the left adds (i - 1),
// so position j holds 1 + (i - 1) * (i - j).
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	string out;
	out.reserve((size_t)N * N / 2 * 4);
	for (int i = 1; i <= N; i++) {
		for (int j = 1; j <= i; j++) {
			if (j > 1) out += ' ';
			out += to_string(1LL + (long long)(i - 1) * (i - j));
		}
		out += '\n';
	}
	cout << out;
	return 0;
}
