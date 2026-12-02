// G252 Maths or Music?
// The secret word is MATHS or MUSIC. Compute the feedback of the
// guess S against each candidate under the stated per-letter
// rule (G: same letter in the same spot; Y: letter occurs in the
// word at a different spot; B: letter absent) - all letters are
// distinct in S and in both candidates, so no duplicate-count
// rule is needed - and compare with the given feedback T.
// Exactly one candidate consistent -> that word; both -> UNSURE
// (at least one is guaranteed consistent).
#include <bits/stdc++.h>
using namespace std;
static string feedback(const string &S, const string &W) {
	string T(5, 'B');
	for (int i = 0; i < 5; i++) {
		if (S[i] == W[i]) T[i] = 'G';
		else if (W.find(S[i]) != string::npos) T[i] = 'Y';
	}
	return T;
}
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	string S, T;
	if (!(cin >> S)) return 0;
	cin >> T;
	bool a = feedback(S, "MATHS") == T;
	bool b = feedback(S, "MUSIC") == T;
	if (a && b) cout << "UNSURE\n";
	else if (a) cout << "MATHS\n";
	else cout << "MUSIC\n";
	return 0;
}
