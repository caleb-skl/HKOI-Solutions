#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, Q;
	if (!(cin >> N >> Q)) return 0;
	string S; cin >> S;
	S = " " + S; // 1-indexed steps
	auto stepOf = [](char c) -> pair<long long,long long> {
		switch (c) {
			case 'R': return {1, 0};
			case 'L': return {-1, 0};
			case 'U': return {0, 1};
			default: return {0, -1}; // D
		}
	};
	vector<long long> px(N + 1, 0), py(N + 1, 0);
	for (int i = 1; i <= N; i++) {
		auto [dx, dy] = stepOf(S[i]);
		px[i] = px[i - 1] + dx;
		py[i] = py[i - 1] + dy;
	}
	long long W = 2LL * N + 3;
	auto key = [&](long long x, long long y) { return (x + N + 1) * W + (y + N + 1); };
	unordered_map<long long,int> firstIdx, lastIdx;
	firstIdx.reserve(2 * N + 10); lastIdx.reserve(2 * N + 10);
	for (int i = 0; i <= N; i++) {
		long long k = key(px[i], py[i]);
		if (!firstIdx.count(k)) firstIdx[k] = i;
		lastIdx[k] = i;
	}
	long long EX = px[N], EY = py[N];
	long long cntR = 0, cntL = 0, cntU = 0, cntD = 0;
	vector<int> pos[256];
	for (int i = 1; i <= N; i++) {
		pos[(unsigned char)S[i]].push_back(i);
		if (S[i] == 'R') cntR++; else if (S[i] == 'L') cntL++;
		else if (S[i] == 'U') cntU++; else cntD++;
	}
	const char dirs[4] = {'R', 'L', 'U', 'D'};
	while (Q--) {
		long long x, y; cin >> x >> y;
		long long k = key(x, y);
		auto it = firstIdx.find(k);
		if (it == firstIdx.end()) { cout << 0 << '\n'; continue; }
		if (x != EX || y != EY) { cout << 1 << '\n'; continue; }
		// T == endpoint: rearrangement can never avoid it. One replacement
		// (at step i, char a -> b) works iff the prefix before i avoids T
		// (i <= first index of T) and no suffix position shifted by
		// delta = step(b) - step(a) hits T, i.e. lastIndex(T - delta) < i.
		int F = it->second;
		bool ok = false;
		for (char a : dirs) {
			auto [ax, ay] = stepOf(a);
			for (char b : dirs) if (b != a) {
				auto [bx, by] = stepOf(b);
				long long zx = x - (bx - ax), zy = y - (by - ay);
				int L = -1;
				if (zx >= -N && zx <= N && zy >= -N && zy <= N) {
					auto jt = lastIdx.find(key(zx, zy));
					if (jt != lastIdx.end()) L = jt->second;
				}
				const vector<int> &v = pos[(unsigned char)a];
				auto itr = upper_bound(v.begin(), v.end(), L);
				if (itr != v.end() && *itr <= F) { ok = true; break; }
			}
			if (ok) break;
		}
		cout << (ok ? 1 : 2) << '\n';
	}
	return 0;
}
