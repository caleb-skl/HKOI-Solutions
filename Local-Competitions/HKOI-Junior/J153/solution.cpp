// J153 Insert Delete: simulate the editor. The document is split
// at the cursor into a left part (before the cursor, in order)
// and a right part (at/after the cursor, stored reversed), so
// every key press is O(1): 'I' toggles Insert/Overtype mode,
// 'D' deletes the character at the cursor (the top of the right
// stack), a typed character is inserted at the cursor in Insert
// mode, or replaces the character at the cursor in Overtype mode
// (appending when the cursor is at the end).
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	string doc, keys;
	getline(cin, doc);
	getline(cin, keys);
	string left, right(doc.rbegin(), doc.rend());
	bool insertMode = true;
	for (char ch : keys) {
		if (ch == 'I') insertMode = !insertMode;
		else if (ch == 'D') {
			if (!right.empty()) right.pop_back();
		} else {
			if (insertMode) {
				left.push_back(ch);
			} else {
				if (!right.empty()) right.pop_back();
				left.push_back(ch);
			}
		}
	}
	cout << left << string(right.rbegin(), right.rend()) << "\n";
	return 0;
}
