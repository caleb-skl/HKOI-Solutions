// T142 Word Game
// Count substrings (contiguous, horizontal or vertical, length >= 2)
// of an n x n matrix that are "good": both endpoints are <= every
// interior element. Per line (row or column) the problem is 1-D:
// a pair (l, r), l < r, is good iff prevLess(r) <= l and
// nextLess(l) >= r, where prevLess/nextLess use strict inequality
// (the nearest position with a strictly smaller value). Indeed,
// a[r] <= all interior elements iff no smaller element than a[r]
// lies strictly inside, i.e. the nearest smaller element to the
// left of r is at position <= l; symmetrically for a[l].
// Counting per line: sweep r from right to left, inserting l into a
// Fenwick tree when the sweep passes nextLess(l), and query how
// many inserted l lie in [prevLess(r), r-1]. O(n log n) per line,
// with all scratch buffers reused across lines.
#include <bits/stdc++.h>
using namespace std;

static vector<int> prevLess_, nextLess_, st_, head_, nxt_, bit_;
static vector<int> seenHead_;

static void bitAdd(int n, int idx, int val) {
	for (int i = idx + 1; i <= n; i += i & -i) bit_[i] += val;
}
static int bitSumPrefix(int idx) {
	int s = 0;
	for (int i = idx + 1; i > 0; i -= i & -i) s += bit_[i];
	return s;
}

static long long countLine(const long long* a, int n) {
	if (n < 2) return 0;
	int top = 0;
	for (int i = 0; i < n; i++) {
		while (top > 0 && a[st_[top - 1]] >= a[i]) top--;
		prevLess_[i] = top ? st_[top - 1] : -1;
		st_[top++] = i;
	}
	top = 0;
	for (int i = n - 1; i >= 0; i--) {
		while (top > 0 && a[st_[top - 1]] >= a[i]) top--;
		nextLess_[i] = top ? st_[top - 1] : n;
		st_[top++] = i;
	}
	// linked-list buckets: head_[v] = first l with nextLess(l) == v
	seenHead_.clear();
	for (int l = 0; l < n; l++) {
		int v = nextLess_[l];
		if (head_[v] == -2) { head_[v] = -1; seenHead_.push_back(v); }
		nxt_[l] = head_[v];
		head_[v] = l;
	}
	fill(bit_.begin(), bit_.begin() + n + 2, 0);
	long long ans = 0;
	if (head_[n] >= 0) for (int l = head_[n]; l != -1; l = nxt_[l]) bitAdd(n, l, 1);
	for (int r = n - 1; r >= 0; r--) {
		if (head_[r] >= 0) for (int l = head_[r]; l != -1; l = nxt_[l]) bitAdd(n, l, 1);
		int lo = max(prevLess_[r], 0), hi = r - 1;
		if (lo <= hi) ans += bitSumPrefix(hi) - (lo ? bitSumPrefix(lo - 1) : 0);
	}
	for (int v : seenHead_) head_[v] = -2;
	return ans;
}

static bool readInt(int& out) {
	int c = getchar_unlocked();
	if (c == EOF) return false;
	while (c != '-' && (c < '0' || c > '9')) { c = getchar_unlocked(); if (c == EOF) return false; }
	bool neg = (c == '-');
	if (neg) c = getchar_unlocked();
	long long v = 0;
	while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = getchar_unlocked(); }
	out = (int)(neg ? -v : v);
	return true;
}
static bool readLong(long long& out) {
	int c = getchar_unlocked();
	if (c == EOF) return false;
	while (c != '-' && (c < '0' || c > '9')) { c = getchar_unlocked(); if (c == EOF) return false; }
	bool neg = (c == '-');
	if (neg) c = getchar_unlocked();
	long long v = 0;
	while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = getchar_unlocked(); }
	out = neg ? -v : v;
	return true;
}

int main() {
	int n;
	if (!readInt(n)) return 0;
	vector<long long> a((size_t)n * n);
	for (size_t i = 0; i < a.size(); i++) readLong(a[i]);
	prevLess_.assign(n, 0); nextLess_.assign(n, 0); st_.assign(n, 0);
	head_.assign(n + 1, -2); nxt_.assign(n, -1); bit_.assign(n + 2, 0);
	long long ans = 0;
	vector<long long> line(n);
	for (int i = 0; i < n; i++) {
		ans += countLine(&a[(size_t)i * n], n);
	}
	for (int j = 0; j < n; j++) {
		for (int i = 0; i < n; i++) line[i] = a[(size_t)i * n + j];
		ans += countLine(line.data(), n);
	}
	printf("%lld\n", ans);
	return 0;
}
