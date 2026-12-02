// J012 Grey Code: output a cyclic Gray code of length n
// starting from the given element. The standard reflected
// Gray code g(i) = i ^ (i >> 1) is a cycle starting at 0;
// XOR-ing every codeword with the given start value preserves
// all Hamming distances, so the result is still a cyclic Gray
// code, now starting at the required element.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n;
	if (!(cin >> n)) return 0;
	string s;
	cin >> s;
	int start = 0;
	for (char c : s) start = start * 2 + (c - '0');
	int total = 1 << n;
	for (int i = 0; i < total; i++) {
		int g = (i ^ (i >> 1)) ^ start;
		for (int b = n - 1; b >= 0; b--) cout << char('0' + ((g >> b) & 1));
		cout << "\n";
	}
	return 0;
}
