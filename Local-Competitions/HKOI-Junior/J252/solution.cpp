// J252 Dual-Election: choose two candidates maximising satisfied
// voters. satisfied(a, b) = cnt[a] + cnt[b] - pairCount(a, b). For a
// fixed a, an optimal partner b either shares a vote with a (so the
// pair term matters) or is a top candidate by count (pair term 0 and
// cnt maximal). Evaluating exactly those pairs is O(N + M).
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, M;
	if (!(cin >> N >> M)) return 0;
	vector<int> cnt(M + 1, 0);
	vector<pair<int, int>> votes;
	votes.reserve(N);
	unordered_map<long long, int> pairCnt;
	pairCnt.reserve(N * 2);
	vector<vector<int>> adj(M + 1);
	for (int i = 0; i < N; i++) {
		int x, y;
		cin >> x >> y;
		votes.push_back({x, y});
		cnt[x]++; cnt[y]++;
		int a = min(x, y), b = max(x, y);
		long long key = (long long)a * (M + 1LL) + b;
		if (pairCnt[key]++ == 0) { adj[x].push_back(y); adj[y].push_back(x); }
	}
	int top1 = 1, top2 = -1;
	for (int c = 1; c <= M; c++) if (cnt[c] > cnt[top1]) top1 = c;
	for (int c = 1; c <= M; c++) if (c != top1 && (top2 == -1 || cnt[c] > cnt[top2])) top2 = c;
	auto pairCount = [&](int a, int b) -> int {
		if (a == b) return 0;
		if (a > b) swap(a, b);
		auto it = pairCnt.find((long long)a * (M + 1LL) + b);
		return it == pairCnt.end() ? 0 : it->second;
	};
	long long best = -1;
	int bestA = top1, bestB = top2 == -1 ? (top1 == 1 ? 2 : 1) : top2;
	auto consider = [&](int a, int b) {
		if (b < 1 || b > M || a == b) return;
		long long v = (long long)cnt[a] + cnt[b] - pairCount(a, b);
		if (v > best) { best = v; bestA = a; bestB = b; }
	};
	for (int a = 1; a <= M; a++) {
		if (cnt[a] == 0) continue;
		consider(a, top1);
		consider(a, top2);
		for (int b : adj[a]) consider(a, b);
	}
	consider(top1, top2); // covers the all-zero corner cases
	cout << bestA << ' ' << bestB << "\n";
	return 0;
}
