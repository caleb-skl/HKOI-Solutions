// T104 Stamp
// Prices in decreasing order b_1 >= ... >= b_N. Placing stamps in that
// order into an r x c grid, each stamp is the leader of a new row, of a
// new column, of both (cost 2v), or a non-leader in a free cell (cost
// 0). F(r, c) = minimum cost to fill an r x c grid completely:
//   F(r, c) = min( F(r-1, c)   + b_{(r-1)c + 1},
//                  F(r, c-1)   + b_{r(c-1) + 1},
//                  F(r-1, c-1) + 2 * b_{(r-1)(c-1) + 1} ),  F(0, 0) = 0.
// The answer is F(r, c) when r*c = N, or F(r, c) plus one more leader
// (the (rc+1)-th stamp, single or double) when the enlarged grid first
// reaches capacity >= N.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	vector<long long> a(N);
	for (int i = 0; i < N; i++) cin >> a[i];
	sort(a.begin(), a.end(), greater<long long>()); // b_1 >= b_2 >= ...
	auto b = [&](long long idx) -> long long { return a[idx - 1]; }; // 1-based
	const long long INF = (1LL << 62);
	long long answer = INF;
	// F stored for all (r, c) with r*c <= N in a hash map keyed by r * (N+1) + c
	unordered_map<long long, long long> F;
	F[0] = 0;
	auto getF = [&](int r, int c) -> long long {
		auto it = F.find((long long)r * (N + 1) + c);
		return it == F.end() ? INF : it->second;
	};
	// iterate by increasing r + c, then r*c
	vector<pair<int,int>> states;
	for (int r = 1; r <= N; r++) {
		for (int c = 1; (long long)r * c <= N; c++) states.emplace_back(r, c);
	}
	sort(states.begin(), states.end(), [](auto &x, auto &y){
		long long px = (long long)x.first * x.second, py = (long long)y.first * y.second;
		if (px != py) return px < py;
		return x.first + x.second < y.first + y.second;
	});
	for (auto [r, c] : states) {
		long long best = INF;
		if (r >= 1 && c >= 1) {
			long long f1 = getF(r - 1, c);
			if (f1 < INF) best = min(best, f1 + b((long long)(r - 1) * c + 1));
			long long f2 = getF(r, c - 1);
			if (f2 < INF) best = min(best, f2 + b((long long)r * (c - 1) + 1));
			long long f3 = getF(r - 1, c - 1);
			if (f3 < INF) best = min(best, f3 + 2 * b((long long)(r - 1) * (c - 1) + 1));
		}
		F[(long long)r * (N + 1) + c] = best;
	}
	// candidate answers
	for (auto &kv : F) {
		long long key = kv.first, val = kv.second;
		if (val >= INF) continue;
		int r = (int)(key / (N + 1)), c = (int)(key % (N + 1));
		long long rc = (long long)r * c;
		if (rc == N) { answer = min(answer, val); continue; }
		if (rc > N || rc == 0 && N > 1) { /* rc==0 handled below via moves */ }
		if (rc < N) {
			long long nb = b(rc + 1);
			// enlarge to (r+1, c): need r >= 1? a grid with 0 rows is only the start
			if ((long long)(r + 1) * c >= N && c >= 1) answer = min(answer, val + nb);
			if ((long long)r * (c + 1) >= N && r >= 1) answer = min(answer, val + nb);
			if ((long long)(r + 1) * (c + 1) >= N) answer = min(answer, val + 2 * nb);
		}
	}
	// start state (0,0): first stamp can open a 1x1 grid (cost 2*b_1) if N == 1 (not in constraints, N >= 2)
	cout << answer << "\n";
	return 0;
}
