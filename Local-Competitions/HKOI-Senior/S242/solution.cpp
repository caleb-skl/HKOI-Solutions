#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	int V = 2 * N - 1;
	vector<long long> C(V + 1);
	for (int i = 1; i <= V; i++) cin >> C[i];
	long long sumA = 0, sumB = 0;
	for (int i = 1; i <= N; i++) sumA += C[i];
	for (int i = N; i <= V; i++) sumB += C[i];
	// minimum of C_u + C_v over all edges (a go-and-return closed walk)
	long long minEdge = LLONG_MAX;
	auto edge = [&](int u, int v) { minEdge = min(minEdge, C[u] + C[v]); };
	for (int i = 1; i < N; i++) edge(i, i + 1);
	edge(N, 1);
	for (int i = N; i < V; i++) edge(i, i + 1);
	edge(V, N);
	int Q;
	cin >> Q;
	vector<pair<int, int>> queries(Q);
	for (int i = 0; i < Q; i++) cin >> queries[i].first >> queries[i].second;
	if (sumA < 0 || sumB < 0 || minEdge < 0) {
		// a negative closed walk exists and can be inserted into any journey
		for (int i = 0; i < Q; i++) cout << 0 << '\n';
		return 0;
	}
	// prefix sums on each cycle for arc sums (inclusive node sums)
	vector<long long> prefA(N + 1, 0), prefB(N + 1, 0);
	for (int i = 1; i <= N; i++) prefA[i] = prefA[i - 1] + C[i];
	for (int i = 1; i <= N; i++) prefB[i] = prefB[i - 1] + C[N + i - 1];
	auto arcDist = [&](const vector<long long>& pref, long long sumCyc, int u, int v,
	                   const vector<long long>& Carr, int base) -> long long {
		// nodes are cycle positions 1..N; Carr index = base + pos - 1
		if (u == v) return Carr[base + u - 1];
		int a = min(u, v), b = max(u, v);
		long long cw = pref[b] - pref[a - 1]; // a..b inclusive
		long long other = sumCyc - cw + Carr[base + u - 1] + Carr[base + v - 1];
		return min(cw, other);
	};
	for (auto [X, Y] : queries) {
		long long d;
		bool inA_X = X <= N, inA_Y = Y <= N;
		if (inA_X && inA_Y) {
			d = arcDist(prefA, sumA, X, Y, C, 1);
		} else if (!inA_X && !inA_Y) {
			d = arcDist(prefB, sumB, X - N + 1, Y - N + 1, C, N);
		} else {
			int aNode = inA_X ? X : Y;       // the one in cycle A
			int bNode = inA_X ? Y : X;       // the one in cycle B
			long long dA = arcDist(prefA, sumA, aNode, N, C, 1);
			long long dB = arcDist(prefB, sumB, 1, bNode - N + 1, C, N);
			d = dA + dB - C[N];
		}
		cout << max(0LL, d) << '\n';
	}
	return 0;
}
