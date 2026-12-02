// PL18A Ambidexterity
// Ambidextrous iff weaker * 100 >= P * dominant (this
// also covers L == R); else the dominant side wins.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long L, R, P;
	if (!(cin >> L >> R >> P)) return 0;
	long long weak = min(L, R), dom = max(L, R);
	if (weak * 100 >= P * dom) {
		cout << "Ambidextrous\n";
	} else if (L > R) {
		cout << "Left-handed\n";
	} else {
		cout << "Right-handed\n";
	}
	return 0;
}
