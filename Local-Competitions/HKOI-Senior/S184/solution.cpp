// S184 Bogo Translate
// Per task: replace each word by its dictionary translation (unknown
// words unchanged), then permute the words: if PattA[i] = PattB[j], the
// i-th word becomes the j-th word of the output.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	string line;
	getline(cin, line); // consume end of line
	unordered_map<string, string> dict;
	for (int i = 0; i < N; i++) {
		string a, b;
		getline(cin, a);
		getline(cin, b);
		dict[a] = b;
	}
	int M;
	cin >> M;
	getline(cin, line);
	for (int task = 0; task < M; task++) {
		string sentence, pa, pb;
		getline(cin, sentence);
		getline(cin, pa);
		getline(cin, pb);
		// split sentence into words (single spaces)
		vector<string> words;
		string cur;
		for (char ch : sentence) {
			if (ch == ' ') { words.push_back(cur); cur.clear(); }
			else cur += ch;
		}
		words.push_back(cur);
		for (auto &w : words) {
			auto it = dict.find(w);
			if (it != dict.end()) w = it->second;
		}
		int x = words.size();
		vector<string> out(x);
		// position of each pattern letter in PattB
		for (int i = 0; i < x; i++) {
			int j = (int)pb.find(pa[i]);
			out[j] = words[i];
		}
		for (int j = 0; j < x; j++) {
			if (j) cout << ' ';
			cout << out[j];
		}
		cout << "\n";
	}
	return 0;
}
