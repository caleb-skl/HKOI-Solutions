// PL19C - camelCaseCounting
// A string is a valid camel-case writing iff its first letter
// is lowercase: the first word then starts lowercase and every
// capital letter simply starts a new word (one-letter words
// allowed). So count the distinct substrings of S whose first
// character is lowercase. With the suffix array, the suffix at
// position p contributes (n - p) - lcp(with the previous suffix
// in SA order) distinct substrings, all starting with S[p].
// Suffix array by radix-sort doubling, LCP by Kasai.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	string S;
	if (!(cin >> S)) return 0;
	int n = (int)S.size();
	vector<int> sa(n), rnk(n), tmp(n);
	for (int i = 0; i < n; i++) { sa[i] = i; rnk[i] = (unsigned char)S[i]; }
	vector<int> sa2(n);
	auto countingSort = [&](int k) {
		int maxv = max(256, n) + 2;
		vector<int> cnt(maxv, 0);
		for (int i = 0; i < n; i++) {
			int key = i + k < n ? rnk[i + k] + 1 : 0;
			cnt[key]++;
		}
		int sum = 0;
		for (int i = 0; i < maxv; i++) { int t = cnt[i]; cnt[i] = sum; sum += t; }
		for (int i = 0; i < n; i++) {
			int idx = sa[i];
			int key = idx + k < n ? rnk[idx + k] + 1 : 0;
			sa2[cnt[key]++] = idx;
		}
		sa.swap(sa2);
	};
	for (int k = 1; k < n; k <<= 1) {
		countingSort(k);
		countingSort(0);
		tmp[sa[0]] = 0;
		int r = 0;
		for (int i = 1; i < n; i++) {
			int cur = sa[i], prev = sa[i - 1];
			if (rnk[cur] != rnk[prev] || ((cur + k < n ? rnk[cur + k] : -1) != (prev + k < n ? rnk[prev + k] : -1))) r++;
			tmp[cur] = r;
		}
		rnk = tmp;
		if (rnk[sa[n - 1]] == n - 1) break;
	}
	// Kasai
	vector<int> rankPos(n), lcp(n);
	for (int i = 0; i < n; i++) rankPos[sa[i]] = i;
	int h = 0;
	for (int i = 0; i < n; i++) {
		int r = rankPos[i];
		if (r == 0) { lcp[r] = 0; continue; }
		int j = sa[r - 1];
		while (i + h < n && j + h < n && S[i + h] == S[j + h]) h++;
		lcp[r] = h;
		if (h) h--;
	}
	long long ans = 0;
	for (int i = 0; i < n; i++) {
		int p = sa[i];
		if (S[p] >= 'a' && S[p] <= 'z') ans += (long long)(n - p) - lcp[i];
	}
	cout << ans << "\n";
	return 0;
}
