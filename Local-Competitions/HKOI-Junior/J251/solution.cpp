// J251 Spelling Bee: reject with TOO SHORT (checked first) or
// NO CENTER LETTER; otherwise score: 4 letters = 1, n >= 5 letters = n,
// plus 7 if the word is a pangram (uses all 7 grid letters).
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	string Cs, H, W;
	if (!(cin >> Cs)) return 0;
	cin >> H >> W;
	auto up = [](string s) { for (char& ch : s) ch = toupper((unsigned char)ch); return s; };
	char C = up(Cs)[0];
	H = up(H); W = up(W);
	if ((int)W.size() < 4) { cout << "TOO SHORT\n"; return 0; }
	if (W.find(C) == string::npos) { cout << "NO CENTER LETTER\n"; return 0; }
	int score = ((int)W.size() == 4) ? 1 : (int)W.size();
	set<char> letters(H.begin(), H.end());
	letters.insert(C);
	set<char> used(W.begin(), W.end());
	bool pangram = true;
	for (char ch : letters) if (!used.count(ch)) pangram = false;
	if (pangram) score += 7;
	cout << score << "\n";
	return 0;
}
