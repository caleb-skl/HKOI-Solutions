// PL22E - Exclusive-or Merging
// Merging a segment into one character replaces it by the
// parity (XOR) of its bits, so T is obtainable iff S can
// be split into |T| consecutive blocks whose parities are
// exactly the characters of T. Taking each block as short
// as possible is optimal: any longer first block differs
// from the shortest one by a parity-0 segment, which can
// be moved into the next block without changing its
// parity. The last block takes the rest of S; its parity
// then matches automatically iff the total parities agree,
// which the greedy enforces by construction.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	string S, T;
	if (!getline(cin, S)) return 0;
	getline(cin, T);
	int n = (int)S.size(), t = (int)T.size();
	int pos = 0;
	for (int j = 0; j + 1 < t; j++) {
		int need = T[j] - '0';
		int reserve = t - 1 - j; // chars needed for the remaining blocks
		int cur = 0;
		bool ok = false;
		while (pos < n - reserve) {
			cur ^= (S[pos] - '0');
			pos++;
			if (cur == need) { ok = true; break; }
		}
		if (!ok) {
			cout << "No\n";
			return 0;
		}
	}
	int cur = 0;
	for (int i = pos; i < n; i++) cur ^= (S[i] - '0');
	cout << (cur == T[t - 1] - '0' ? "Yes\n" : "No\n");
	return 0;
}
