#include <bits/stdc++.h>
using namespace std;

// Parse giving the maximum value: every character is its own digit.
vector<int> parseMax(const string &s) {
	vector<int> d;
	d.reserve(s.size());
	for (char c : s) d.push_back(c - '0');
	return d;
}
// Parse giving the minimum value: merge every "10" into the digit 10.
// Occurrences of "10" never overlap, and fewer digits always means a
// smaller value (digits are < 11 and the leading digit is >= 1).
vector<int> parseMin(const string &s) {
	vector<int> d;
	d.reserve(s.size());
	for (size_t i = 0; i < s.size();) {
		if (s[i] == '1' && i + 1 < s.size() && s[i + 1] == '0') { d.push_back(10); i += 2; }
		else { d.push_back(s[i] - '0'); i += 1; }
	}
	return d;
}
// Compare two base-11 digit sequences: -1, 0, 1.
int cmp(const vector<int> &a, const vector<int> &b) {
	if (a.size() != b.size()) return a.size() < b.size() ? -1 : 1;
	for (size_t i = 0; i < a.size(); i++)
		if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1;
	return 0;
}
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	string X, Y;
	if (!(cin >> X)) return 0;
	cin >> Y;
	vector<int> minX = parseMin(X), maxX = parseMax(X);
	vector<int> minY = parseMin(Y), maxY = parseMax(Y);
	if (cmp(minX, maxY) > 0) cout << ">\n";
	else if (cmp(maxX, minY) < 0) cout << "<\n";
	else cout << "?\n";
	return 0;
}
