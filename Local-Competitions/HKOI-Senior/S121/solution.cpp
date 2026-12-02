// S121 Infinite Coding
// Moving a session costs its weight; unmoved sessions keep their
// circular order. Equivalently choose a circular arc A to keep: pay
// the Coding weights outside A plus the non-Coding weights inside A.
// Answer = totalCodingWeight - max(0, max arc gain), where position i
// contributes +w_i if Coding and -w_i otherwise. Maximum subarray sum
// on a circle with arcs of length at most N, via prefix sums and a
// monotone deque in O(N).
#include <bits/stdc++.h>
using namespace std;
// fast input
struct FastIn {
	static const int SZ = 1 << 20;
	char buf[SZ]; int idx, size;
	FastIn() : idx(0), size(0) {}
	inline char getChar() {
		if (idx >= size) { size = fread(buf, 1, SZ, stdin); idx = 0; if (!size) return 0; }
		return buf[idx++];
	}
	template <typename T> bool nextInt(T &out) {
		char c; T sign = 1; T val = 0;
		c = getChar();
		if (!c) return false;
		while (c != '-' && (c < '0' || c > '9')) { c = getChar(); if (!c) return false; }
		if (c == '-') { sign = -1; c = getChar(); }
		for (; c >= '0' && c <= '9'; c = getChar()) val = val * 10 + (c - '0');
		out = val * sign;
		return true;
	}
} in;
int main() {
	int N;
	long long M;
	if (!in.nextInt(N)) return 0;
	in.nextInt(M);
	vector<long long> s(N);
	for (int i = 0; i < N; i++) { long long w; in.nextInt(w); s[i] = -w; }
	long long totalCoding = 0;
	long long idx;
	vector<char> isCod(N, 0);
	while (in.nextInt(idx)) {
		if (idx >= 1 && idx <= N && !isCod[idx - 1]) {
			isCod[idx - 1] = 1;
			totalCoding += -s[idx - 1];
			s[idx - 1] = -s[idx - 1];
		}
	}
	// max arc gain on the circle, arcs of length 1..N (empty allowed via best=0)
	// ring-buffer deque; live entries span a window of at most N+1 indices
	long long best = 0;
	int cap = N + 2;
	vector<int> dqIdx(cap);
	vector<long long> dqVal(cap);
	int head = 0, tail = 0; // deque occupies ring positions [head, tail)
	auto pushBack = [&](int idx, long long val) {
		dqIdx[tail % cap] = idx; dqVal[tail % cap] = val; tail++;
	};
	pushBack(0, 0);
	long long cur = 0; // P[j]
	for (int j = 1; j <= 2 * N - 1; j++) {
		cur += s[(j - 1) % N]; // P[j]
		while (head < tail && dqIdx[head % cap] < j - N) head++;
		if (head < tail) best = max(best, cur - dqVal[head % cap]);
		while (head < tail && dqVal[(tail - 1) % cap] >= cur) tail--;
		pushBack(j, cur);
	}
	long long ans = totalCoding - best;
	printf("%lld\n", ans);
	return 0;
}
