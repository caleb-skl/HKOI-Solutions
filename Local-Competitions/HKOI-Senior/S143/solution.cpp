// S143 Input Method
// Each typed word differs from exactly one dictionary word in exactly
// one position. Masking position i of a word gives a key shared exactly
// by word pairs at Hamming distance <= 1 that differ at i (or agree);
// index the dictionary by (i, masked word), then for each typed word
// check the candidates at each position for Hamming distance exactly 1.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, L;
	if (!(cin >> N >> L)) return 0;
	vector<string> dict(N);
	for (int i = 0; i < N; i++) cin >> dict[i];
	unordered_map<string, vector<int>> idx;
	idx.reserve((size_t)N * L * 2);
	string key;
	for (int i = 0; i < N; i++) {
		for (int p = 0; p < L; p++) {
			key = dict[i];
			key[p] = '{'; // separator char outside 'a'..'z'; position is implicit in the changed char? no - include p
			key = to_string(p) + ":" + key;
			idx[key].push_back(i);
		}
	}
	int W; cin >> W;
	for (int q = 0; q < W; q++) {
		string w; cin >> w;
		string ans;
		for (int p = 0; p < L && ans.empty(); p++) {
			key = w;
			key[p] = '{';
			key = to_string(p) + ":" + key;
			auto it = idx.find(key);
			if (it == idx.end()) continue;
			for (int di : it->second) {
				int diff = 0;
				for (int j = 0; j < L; j++) if (dict[di][j] != w[j]) diff++;
				if (diff == 1) { ans = dict[di]; break; }
			}
		}
		cout << ans << "\n";
	}
	return 0;
}
