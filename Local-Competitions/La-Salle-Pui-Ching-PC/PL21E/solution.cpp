// PL21E - Escape the Cube
// Each coordinate starts at the digit sum of its
// 3-digit serial part. Move i changes every coordinate
// by a digit difference of its own serial part:
// i mod 3 == 1: d1 - d2; i mod 3 == 2: d2 - d3;
// i mod 3 == 0: d3 - d1. The three deltas of a full
// cycle sum to 0, so after M moves only the first
// M mod 3 deltas of a cycle survive.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	string s[3];
	if (!(cin >> s[0] >> s[1] >> s[2])) return 0;
	long long M;
	cin >> M;
	long long pos[3];
	for (int k = 0; k < 3; k++) {
		int d1 = s[k][0] - '0', d2 = s[k][1] - '0', d3 = s[k][2] - '0';
		pos[k] = d1 + d2 + d3;
		long long delta1 = d1 - d2, delta2 = d2 - d3;
		if (M % 3 >= 1) pos[k] += delta1;
		if (M % 3 >= 2) pos[k] += delta2;
	}
	cout << pos[0] << ' ' << pos[1] << ' ' << pos[2] << "\n";
	return 0;
}
