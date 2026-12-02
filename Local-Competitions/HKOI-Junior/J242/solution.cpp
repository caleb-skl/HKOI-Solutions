// J242 Digit Cipher: find a letter->digit bijection under which the
// strings decode to consecutive integers (no leading zeros), or -1.
// The given permutation M is checked first (decode with __int128).
// Otherwise constraints are derived per adjacent pair: the common
// prefix ends exactly at the incremented digit; the remaining suffix
// of the first string is one repeated letter (digit 9), of the second
// one repeated letter (digit 0), and the digits at the increment
// position differ by 1. Successor edges between letters form chains
// that are placed on the digit line 0..9 honouring forced digits and
// the rule that a leading letter is never 0.
#include <bits/stdc++.h>
using namespace std;
using i128 = __int128_t;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	string M;
	cin >> M;
	vector<string> C(N);
	for (int i = 0; i < N; i++) cin >> C[i];

	auto decodeAll = [&](const array<int, 10>& letterDigit, vector<i128>& vals) -> bool {
		vals.assign(N, 0);
		for (int i = 0; i < N; i++) {
			const string& s = C[i];
			if (s.size() > 1 && letterDigit[s[0] - 'A'] == 0) return false;
			i128 v = 0;
			for (char ch : s) v = v * 10 + letterDigit[ch - 'A'];
			vals[i] = v;
		}
		for (int i = 1; i < N; i++) if (vals[i] != vals[i - 1] + 1) return false;
		return true;
	};
	// 1) try M: M[d] is the letter for digit d
	{
		array<int, 10> ld;
		ld.fill(-1);
		for (int d = 0; d < 10; d++) ld[M[d] - 'A'] = d;
		vector<i128> vals;
		if (decodeAll(ld, vals)) { cout << M << "\n"; return 0; }
	}
	// 2) derive constraints
	array<int, 10> forced; // letter -> digit or -1
	forced.fill(-1);
	array<int, 10> succ, pred;
	succ.fill(-1); pred.fill(-1);
	bool bad = false;
	auto force = [&](int letter, int digit) {
		if (forced[letter] != -1 && forced[letter] != digit) bad = true;
		forced[letter] = digit;
	};
	auto addSucc = [&](int a, int b) { // digit(b) = digit(a) + 1
		if (succ[a] != -1 && succ[a] != b) bad = true;
		if (pred[b] != -1 && pred[b] != a) bad = true;
		succ[a] = b; pred[b] = a;
	};
	vector<int> isLeading(10, 0);
	for (auto& s : C) if (s.size() > 1) isLeading[s[0] - 'A'] = 1;
	for (int i = 0; i + 1 < N && !bad; i++) {
		const string& s = C[i];
		const string& t = C[i + 1];
		if (t.size() == s.size()) {
			int m = (int)s.size();
			int q = 0;
			while (q < m && s[q] == t[q]) q++;
			if (q == m) { bad = true; break; } // identical strings cannot be consecutive
			// suffixes after q must be constant
			for (int j = q + 2; j < m; j++) {
				if (s[j] != s[q + 1] || t[j] != t[q + 1]) bad = true;
			}
			if (q + 1 < m) {
				force(s[q + 1] - 'A', 9);
				force(t[q + 1] - 'A', 0);
			}
			addSucc(s[q] - 'A', t[q] - 'A');
		} else if (t.size() == s.size() + 1) {
			// s = 99..9, t = 10..0
			for (char ch : s) if (ch != s[0]) bad = true;
			for (size_t j = 1; j < t.size(); j++) if (t[j] != t[1]) bad = true;
			force(s[0] - 'A', 9);
			force(t[0] - 'A', 1);
			if (t.size() > 1) force(t[1] - 'A', 0);
		} else bad = true;
	}
	if (bad) { cout << -1 << "\n"; return 0; }
	// forced digits must be distinct unless same letter
	{
		array<int, 10> usedBy;
		usedBy.fill(-1);
		for (int l = 0; l < 10; l++) if (forced[l] >= 0) {
			if (usedBy[forced[l]] != -1 && usedBy[forced[l]] != l) bad = true;
			usedBy[forced[l]] = l;
		}
	}
	if (bad) { cout << -1 << "\n"; return 0; }
	// build chains from successor edges
	vector<vector<int>> chains;
	vector<int> inChain(10, 0);
	for (int l = 0; l < 10; l++) if (pred[l] == -1) {
		vector<int> chain;
		for (int x = l; x != -1; x = succ[x]) { chain.push_back(x); inChain[x] = 1; }
		if (!chain.empty()) chains.push_back(chain);
	}
	for (int l = 0; l < 10; l++) if (!inChain[l]) bad = true; // cycle in successor graph
	if (bad) { cout << -1 << "\n"; return 0; }
	// anchored chains: check internal consistency, record fixed positions
	struct Item { vector<int> letters; int anchorPos; int anchorDigit; };
	vector<Item> items;
	for (auto& ch : chains) {
		Item it{ch, -1, -1};
		for (int pos = 0; pos < (int)ch.size(); pos++) {
			int f = forced[ch[pos]];
			if (f >= 0) {
				int startDigit = f - pos;
				if (it.anchorPos == -1) { it.anchorPos = pos; it.anchorDigit = f; }
				else if (it.anchorDigit - it.anchorPos != startDigit) bad = true;
			}
		}
		items.push_back(it);
	}
	if (bad) { cout << -1 << "\n"; return 0; }
	// place chains on digits 0..9
	array<int, 10> digitLetter;
	digitLetter.fill(-1);
	vector<Item> anchored, free_;
	for (auto& it : items) (it.anchorPos >= 0 ? anchored : free_).push_back(it);
	for (auto& it : anchored) {
		int start = it.anchorDigit - it.anchorPos;
		if (start < 0 || start + (int)it.letters.size() - 1 > 9) bad = true;
		else for (int pos = 0; pos < (int)it.letters.size(); pos++) {
			int d = start + pos;
			if (digitLetter[d] != -1) bad = true;
			digitLetter[d] = it.letters[pos];
		}
	}
	if (bad) { cout << -1 << "\n"; return 0; }
	sort(free_.begin(), free_.end(), [](const Item& a, const Item& b) { return a.letters.size() > b.letters.size(); });
	array<int, 10> solution;
	solution.fill(-1);
	function<bool(int)> place = [&](int idx) -> bool {
		if (idx == (int)free_.size()) {
			// full assignment: check leading-zero rule and verify
			array<int, 10> ld;
			ld.fill(-1);
			for (int d = 0; d < 10; d++) if (digitLetter[d] >= 0) ld[digitLetter[d]] = d;
			for (int l = 0; l < 10; l++) if (ld[l] == -1) return false;
			if (isLeading[digitLetter[0]]) return false;
			vector<i128> vals;
			if (!decodeAll(ld, vals)) return false;
			solution = digitLetter;
			return true;
		}
		auto& it = free_[idx];
		int len = it.letters.size();
		for (int start = 0; start + len - 1 <= 9; start++) {
			bool ok = true;
			for (int pos = 0; pos < len; pos++) if (digitLetter[start + pos] != -1) ok = false;
			if (!ok) continue;
			if (start == 0 && isLeading[it.letters[0]]) continue;
			for (int pos = 0; pos < len; pos++) digitLetter[start + pos] = it.letters[pos];
			if (place(idx + 1)) return true;
			for (int pos = 0; pos < len; pos++) digitLetter[start + pos] = -1;
		}
		return false;
	};
	if (!place(0)) { cout << -1 << "\n"; return 0; }
	string out;
	for (int d = 0; d < 10; d++) out.push_back(char('A' + solution[d]));
	cout << out << "\n";
	return 0;
}
