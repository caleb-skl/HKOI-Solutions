// J111 WippiLeaks: the encryption is a Caesar shift by D within
// each case. X is the kth most frequent letter (case-insensitive)
// of the original message and Y the kth most frequent letter of
// the encrypted message (the reading the page's worked example
// and sample both confirm); then D = (Y - X) mod 26 and the
// message is decrypted by shifting every letter back by D,
// preserving case and leaving non-letters unchanged. Frequency
// ties are broken by first occurrence; the statement guarantees
// a unique solution.
#include <bits/stdc++.h>
using namespace std;

char kthFrequent(const string& msg, int k) {
	int cnt[26] = {0};
	int first[26];
	fill(begin(first), end(first), INT_MAX);
	for (int i = 0; i < (int)msg.size(); i++) {
		unsigned char ch = msg[i];
		if (isalpha(ch)) {
			int id = tolower(ch) - 'a';
			cnt[id]++;
			first[id] = min(first[id], i);
		}
	}
	vector<int> ids;
	for (int i = 0; i < 26; i++) if (cnt[i] > 0) ids.push_back(i);
	sort(ids.begin(), ids.end(), [&](int a, int b) {
		if (cnt[a] != cnt[b]) return cnt[a] > cnt[b];
		return first[a] < first[b];
	});
	return 'a' + ids[k - 1];
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int k;
	char X;
	if (!(cin >> k >> X)) return 0;
	string msg;
	getline(cin, msg); // consume the rest of the first line
	getline(cin, msg);
	char Y = kthFrequent(msg, k);
	int D = (Y - X + 26) % 26;
	for (char& ch : msg) {
		if (ch >= 'A' && ch <= 'Z') ch = 'A' + (ch - 'A' - D + 26) % 26;
		else if (ch >= 'a' && ch <= 'z') ch = 'a' + (ch - 'a' - D + 26) % 26;
	}
	cout << msg << "\n";
	return 0;
}
