// J171 Acronym: a guess is reasonable iff the acronym A is a
// subsequence of the guess's words' initials and of S's words'
// initials (the sample shows the S-side condition involves only
// initials: the chosen word "olimpiada" does not occur in S). For a
// reasonable guess, output the standard form of the
// lexicographically smallest subsequence T of the guess such that
// A is a subsequence of T's initials -- the sample's answer keeps
// the word "en" because, comparing raw ASCII words, "en" <
// "informatica" at the first differing position. Words are
// compared as raw strings (the statement's example 'B' < 'b');
// standard form is applied only for output. The smallest T is
// built greedily: with k letters of A already covered, the next
// word is the smallest word (earliest occurrence on ties) that
// still allows completion, where completion feasibility uses
// f[i], the longest suffix of A matchable from word i onward.
// Non-covering words need f[j + 1] >= M - k; words whose initial
// is A[k] (they advance the cover) need only f[j + 1] >= M - k - 1.
#include <bits/stdc++.h>
using namespace std;

vector<string> splitWords(const string& line) {
	vector<string> out;
	string cur;
	for (char ch : line) {
		if (ch == ' ') {
			if (!cur.empty()) { out.push_back(cur); cur.clear(); }
		} else cur.push_back(ch);
	}
	if (!cur.empty()) out.push_back(cur);
	return out;
}
char initialOf(const string& w) {
	return toupper((unsigned char)w[0]);
}
string standardForm(const string& w) {
	string s = w;
	s[0] = toupper((unsigned char)s[0]);
	for (size_t i = 1; i < s.size(); i++) s[i] = tolower((unsigned char)s[i]);
	return s;
}
bool isSubseqInitials(const string& A, const vector<string>& words) {
	size_t t = 0;
	for (auto& w : words) {
		if (t < A.size() && initialOf(w) == A[t]) t++;
	}
	return t == A.size();
}

// segment tree over a list of word indices, minimum by (word, index)
struct SegMin {
	int n = 1;
	vector<int> t;
	const vector<int>* idxs;
	const vector<string>* words;
	SegMin() {}
	SegMin(const vector<int>* idxs_, const vector<string>* words_) { init(idxs_, words_); }
	void init(const vector<int>* idxs_, const vector<string>* words_) {
		idxs = idxs_; words = words_;
		n = 1;
		while (n < (int)idxs->size()) n *= 2;
		t.assign(2 * n, -1);
		for (int i = 0; i < (int)idxs->size(); i++) t[n + i] = i;
		for (int i = n - 1; i > 0; i--) t[i] = better(t[2 * i], t[2 * i + 1]);
	}
	int better(int a, int b) const {
		if (a < 0) return b;
		if (b < 0) return a;
		int ia = (*idxs)[a], ib = (*idxs)[b];
		const string& wa = (*words)[ia];
		const string& wb = (*words)[ib];
		if (wa != wb) return wa < wb ? a : b;
		return ia < ib ? a : b;
	}
	int query(int l, int r) const { // returns list position or -1
		if (l > r) return -1;
		l += n; r += n;
		int res = -1;
		while (l <= r) {
			if (l % 2 == 1) res = better(res, t[l++]);
			if (r % 2 == 0) res = better(res, t[r--]);
			l /= 2; r /= 2;
		}
		return res;
	}
};

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	string A, line;
	if (!getline(cin, A)) return 0;
	while (!A.empty() && (A.back() == '\r' || A.back() == ' ')) A.pop_back();
	getline(cin, line);
	int Q = stoi(line);
	vector<string> guessLines;
	for (int i = 0; i < Q; i++) {
		getline(cin, line);
		while (!line.empty() && line.back() == '\r') line.pop_back();
		guessLines.push_back(line);
	}
	string sLine;
	getline(cin, sLine);
	while (!sLine.empty() && sLine.back() == '\r') sLine.pop_back();
	vector<string> swords = splitWords(sLine);
	bool sOk = isSubseqInitials(A, swords);
	int M = (int)A.size();
	vector<int> allIdx;
	for (auto& gl : guessLines) {
		if (!sOk) {
			cout << "No :(\n";
			continue;
		}
		vector<string> words = splitWords(gl);
		int n = (int)words.size();
		vector<char> init(n);
		for (int i = 0; i < n; i++) init[i] = initialOf(words[i]);
		vector<int> f(n + 1, 0);
		for (int i = n - 1; i >= 0; i--) {
			f[i] = f[i + 1];
			if (f[i] < M && init[i] == A[M - 1 - f[i]]) f[i]++;
		}
		if (f[0] < M) {
			cout << "No :(\n";
			continue;
		}
		// segment tree over all words, and per-letter occurrence lists
		allIdx.resize(n);
		iota(allIdx.begin(), allIdx.end(), 0);
		SegMin segAll(&allIdx, &words);
		vector<int> occ[26];
		for (int i = 0; i < n; i++) occ[init[i] - 'A'].push_back(i);
		SegMin segs[26];
		for (int c = 0; c < 26; c++) if (!occ[c].empty()) segs[c].init(&occ[c], &words);
		// largest index with f[idx + 1] >= need, via binary search (f non-increasing)
		auto imaxFor = [&](int need) {
			int lo = 0, hi = n - 1, ans = -1;
			while (lo <= hi) {
				int mid = (lo + hi) / 2;
				if (f[mid + 1] >= need) { ans = mid; lo = mid + 1; }
				else hi = mid - 1;
			}
			return ans;
		};
		vector<int> chosen;
		int prev = -1, k = 0;
		bool bad = false;
		while (k < M) {
			int imaxNon = imaxFor(M - k);
			int imaxAdv = imaxFor(M - k - 1);
			int bestWord = -1;
			// (a) any word in (prev, imaxNon]
			{
				int p = segAll.query(prev + 1, imaxNon);
				if (p >= 0) bestWord = allIdx[p];
			}
			// (b) advancing-letter words in (imaxNon, imaxAdv]
			{
				const vector<int>& oc = occ[A[k] - 'A'];
				int pLo = upper_bound(oc.begin(), oc.end(), max(prev, imaxNon)) - oc.begin();
				int pHi = upper_bound(oc.begin(), oc.end(), imaxAdv) - oc.begin() - 1;
				int p = segs[A[k] - 'A'].query(pLo, pHi);
				if (p >= 0) {
					int wi = oc[p];
					if (bestWord < 0 || words[wi] < words[bestWord] ||
						(words[wi] == words[bestWord] && wi < bestWord))
						bestWord = wi;
				}
			}
			if (bestWord < 0) { bad = true; break; }
			chosen.push_back(bestWord);
			if (init[bestWord] == A[k]) k++;
			prev = bestWord;
		}
		if (bad) {
			cout << "No :(\n";
			continue;
		}
		for (size_t i = 0; i < chosen.size(); i++) {
			if (i) cout << ' ';
			cout << standardForm(words[chosen[i]]);
		}
		cout << "\n";
	}
	return 0;
}
