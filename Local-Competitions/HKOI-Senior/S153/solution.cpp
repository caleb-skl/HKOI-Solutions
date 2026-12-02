// S153 Secret Message
// Inverse Burrows-Wheeler transform. b is the last column of the sorted
// rotations of s; '.' sorts before 'A'..'Z' (plain ASCII order). The LF
// mapping sends each row to the row of the rotation starting one
// character earlier; s is the row whose last character is '.', and
// walking LF from that row reads s backwards.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	string b;
	if (!(cin >> b)) return 0;
	int n = (int)b.size();
	vector<int> C(256, 0);
	for (char ch : b) C[(unsigned char)ch]++;
	int sum = 0;
	for (int c = 0; c < 256; c++) { int t = C[c]; C[c] = sum; sum += t; }
	vector<int> occ(n), LF(n);
	vector<int> seen(256, 0);
	for (int i = 0; i < n; i++) {
		unsigned char c = b[i];
		occ[i] = seen[c]++;
		LF[i] = C[c] + occ[i];
	}
	int row = -1;
	for (int i = 0; i < n; i++) if (b[i] == '.') row = i;
	string s;
	s.reserve(n);
	int x = row;
	for (int i = 0; i < n; i++) { s.push_back(b[x]); x = LF[x]; }
	reverse(s.begin(), s.end());
	cout << s << "\n";
	return 0;
}
