// J053 Word Wrap: reformat each paragraph greedily -- pack as
// many words per line as fit within width W, words separated
// by single spaces, no leading/trailing spaces; paragraphs
// are separated by one blank line. Input: W, then N (number of
// words); the remaining lines are words, with blank lines
// marking paragraph ends.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	string line;
	int W, N;
	if (!getline(cin, line)) return 0;
	W = stoi(line);
	getline(cin, line);
	N = stoi(line);
	vector<vector<string>> paras;
	vector<string> cur;
	int read = 0;
	while (read < N && getline(cin, line)) {
		if (!line.empty() && line.back() == '\r') line.pop_back();
		if (line.empty()) {
			if (!cur.empty()) {
				paras.push_back(cur);
				cur.clear();
			}
		} else {
			cur.push_back(line);
			read++;
		}
	}
	if (!cur.empty()) paras.push_back(cur);
	for (size_t pi = 0; pi < paras.size(); pi++) {
		if (pi) cout << "\n";
		int len = 0;
		for (size_t wi = 0; wi < paras[pi].size(); wi++) {
			const string& w = paras[pi][wi];
			if (wi == 0) {
				cout << w;
				len = (int)w.size();
			} else if (len + 1 + (int)w.size() <= W) {
				cout << ' ' << w;
				len += 1 + (int)w.size();
			} else {
				cout << "\n" << w;
				len = (int)w.size();
			}
		}
		cout << "\n";
	}
	return 0;
}
