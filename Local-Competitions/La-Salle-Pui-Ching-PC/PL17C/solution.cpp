// PL17C Cheering
// Count occurrences of "LSC" and of "PCMS" as substrings and
// report the larger (or Tie). Neither pattern has a proper
// border ("L" != "C", "P" != "S"), so occurrences can never
// overlap themselves and a plain scan counts them all.
#include <bits/stdc++.h>
using namespace std;
static long long countOcc(const string &s, const string &p) {
	long long c = 0;
	for (size_t i = 0; i + p.size() <= s.size(); i++)
		if (s.compare(i, p.size(), p) == 0) c++;
	return c;
}
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	string s;
	if (!(cin >> s)) return 0;
	long long A = countOcc(s, "LSC");
	long long B = countOcc(s, "PCMS");
	cout << (A > B ? "LSC" : A < B ? "PCMS" : "Tie") << "\n";
	return 0;
}
