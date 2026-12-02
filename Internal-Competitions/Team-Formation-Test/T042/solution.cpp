// T042 Game of Life IV: output f^M(1) for a functional graph.
// N up to 2^21 - 1 and only 10 MB of memory, so f is stored once as int32
// and the cycle is found with Floyd's algorithm in O(1) extra memory.
#include <bits/stdc++.h>
using namespace std;

static inline bool readInt(int& out) {
	int c = getchar_unlocked();
	if (c == EOF) return false;
	while (c != '-' && (c < '0' || c > '9')) {
		c = getchar_unlocked();
		if (c == EOF) return false;
	}
	bool neg = (c == '-');
	if (neg) c = getchar_unlocked();
	int v = 0;
	while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = getchar_unlocked(); }
	out = neg ? -v : v;
	return true;
}

int main() {
	int N;
	long long M;
	{
		int m32;
		if (!readInt(N)) return 0;
		readInt(m32);
		M = m32;
	}
	vector<int> f(N + 1);
	for (int i = 1; i <= N; i++) readInt(f[i]);
	auto step = [&](int x) { return f[x]; };
	if (M == 0) { printf("1\n"); return 0; }
	// Floyd: find a meeting point inside the cycle
	int tort = step(1), hare = step(step(1));
	while (tort != hare) { tort = step(tort); hare = step(step(hare)); }
	// mu: distance from 1 to the cycle entry
	int mu = 0;
	tort = 1;
	while (tort != hare) { tort = step(tort); hare = step(hare); mu++; }
	// lambda: cycle length
	int lam = 1;
	hare = step(tort);
	while (tort != hare) { hare = step(hare); lam++; }
	long long target;
	if (M <= mu) target = M;
	else target = mu + (M - mu) % lam;
	int x = 1;
	for (long long i = 0; i < target; i++) x = step(x);
	printf("%d\n", x);
	return 0;
}
