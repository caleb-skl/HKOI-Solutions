// J221 Bus Route Category: parse the optional letter prefix, the
// number (1..999, no leading zeros) and the optional letter suffix,
// map each part to its category, reject invalid parts and the two
// incompatible pairs, and print the categories in the order C, B, D,
// A (skipping Normal, except that a single "Normal" is appended when
// A, B and D are all Normal).
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	string s;
	if (!(cin >> s)) return 0;
	size_t i = 0;
	string pre, suf;
	if (isalpha((unsigned char)s[0])) { pre = s.substr(0, 1); i = 1; }
	size_t j = i;
	while (j < s.size() && isdigit((unsigned char)s[j])) j++;
	string num = s.substr(i, j - i);
	if (j < s.size()) suf = s.substr(j, 1);
	string A, B, C, D;
	// Category A: prefix
	if (pre.empty()) A = "Normal";
	else if (pre == "A") A = "Airport";
	else if (pre == "B") A = "Border";
	else if (pre == "N") A = "Overnight";
	else A = "Invalid";
	// Category B: hundreds digit
	if (num.size() < 3) B = "Normal";
	else if (num[0] == '1') B = "Cross River";
	else if (num[0] == '2') B = "Air-conditioned";
	else if (num[0] == '3') B = "Holiday";
	else B = "Invalid";
	// Category C: tens digit
	if (num.size() < 2) C = "Downtown";
	else {
		char t = num[num.size() - 2];
		if (t == '0' || t == '1' || t == '2') C = "Downtown";
		else if (t == '3' || t == '4') C = "West District";
		else if (t == '7') C = "North District";
		else if (t == '9') C = "East District";
		else C = "Invalid";
	}
	// Category D: suffix
	if (suf.empty() || suf == "A" || suf == "B" || suf == "C") D = "Normal";
	else if (suf == "P") D = "Peak Hour";
	else if (suf == "S") D = "Special";
	else if (suf == "X") D = "Express";
	else D = "Invalid";
	bool invalid = (A == "Invalid" || B == "Invalid" || C == "Invalid" || D == "Invalid")
		|| (A == "Overnight" && D == "Peak Hour")
		|| (B == "Holiday" && D == "Peak Hour");
	if (invalid) {
		cout << "Invalid\n";
		return 0;
	}
	vector<string> out;
	out.push_back(C);
	if (B != "Normal") out.push_back(B);
	if (D != "Normal") out.push_back(D);
	if (A != "Normal") out.push_back(A);
	if (A == "Normal" && B == "Normal" && D == "Normal") out.push_back("Normal");
	for (size_t k = 0; k < out.size(); k++) {
		if (k) cout << ' ';
		cout << out[k];
	}
	cout << "\n";
	return 0;
}
