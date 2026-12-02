// T184 Hackerland's Got Talent
// Arrange N acts (qualities Q_i) into rounds 1..N to maximise
// sum_{i=2..N} W_i * max(0, Q_{P_i} - Q_{P_{i-1}}). Output the maximum
// score and an achieving permutation.
// Exact Held-Karp DP over subsets for N <= 20. For larger N a simulated
// annealing heuristic (swap / relocation moves) seeded with greedy and
// recursive constructions is used; see README for the exactness scope.
#include <bits/stdc++.h>
using namespace std;

int N;
vector<int> Q, W; // W[i] = weight of round i+2 (0-based), size N-1

long long scoreOf(const vector<int> &p) {
	long long s = 0;
	for (int i = 1; i < N; i++) {
		int d = Q[p[i]] - Q[p[i - 1]];
		if (d > 0) s += (long long)W[i - 1] * d;
	}
	return s;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!(cin >> N)) return 0;
	Q.resize(N);
	for (int i = 0; i < N; i++) cin >> Q[i];
	W.resize(max(0, N - 1));
	for (int i = 0; i < N - 1; i++) cin >> W[i];
	vector<int> perm(N);
	iota(perm.begin(), perm.end(), 0);
	long long answer = -1;
	if (N <= 20) {
		int M = 1 << N;
		vector<int> dp((size_t)M * N, -1);
		auto at = [&](int mask, int last) -> int& { return dp[(size_t)mask * N + last]; };
		for (int i = 0; i < N; i++) at(1 << i, i) = 0;
		for (int mask = 1; mask < M; mask++) {
			int k = __builtin_popcount((unsigned)mask); // acts placed = rounds 1..k
			if (k >= N) continue;
			// next round is k+1, its weight index is k-1 (W_{k+1} -> W[k-1])
			for (int last = 0; last < N; last++) {
				int cur = at(mask, last);
				if (cur < 0) continue;
				for (int j = 0; j < N; j++) if (!(mask & (1 << j))) {
					int d = Q[j] - Q[last];
					// j is placed at round k+1; its weight W_{k+1} is stored at index k-1
					int add = (d > 0) ? W[k - 1] * d : 0;
					int &ref = at(mask | (1 << j), j);
					ref = max(ref, cur + add);
				}
			}
		}
		int full = M - 1, bestLast = 0;
		for (int i = 0; i < N; i++) if (at(full, i) > at(full, bestLast)) bestLast = i;
		answer = at(full, bestLast);
		// reconstruct by walking predecessors
		vector<int> rev;
		int mask = full, last = bestLast;
		while (true) {
			rev.push_back(last);
			if (mask == (1 << last)) break;
			int pmask = mask ^ (1 << last);
			int k = __builtin_popcount((unsigned)pmask); // rounds placed before 'last' was added: last is at round k+1
			bool found = false;
			for (int p = 0; p < N; p++) if (pmask & (1 << p)) {
				int prev = at(pmask, p);
				if (prev < 0) continue;
				int d = Q[last] - Q[p];
				int add = (d > 0) ? W[k - 1] * d : 0; // round of 'last' is k+1, weight index k-1
				if (prev + add == at(mask, last)) { mask = pmask; last = p; found = true; break; }
			}
			if (!found) break; // cannot happen
		}
		reverse(rev.begin(), rev.end());
		perm = rev;
	} else {
		// Heuristic: simulated annealing with swap and relocation moves.
		mt19937 rng(20261201);
		auto deltaSwap = [&](const vector<int> &p, int i, int j) {
			// positions i<j (0-based rounds); affected boundaries: pairs (t-1,t) for t in {i, i+1, j, j+1} intersect [1, N-1] (t = right round index)
			long long before = 0, after = 0;
			vector<int> aff;
			for (int t : {i, i + 1, j, j + 1}) if (t >= 1 && t < N) aff.push_back(t);
			sort(aff.begin(), aff.end());
			aff.erase(unique(aff.begin(), aff.end()), aff.end());
			auto valAt = [&](const vector<int> &pp, int idx) { return Q[pp[idx]]; };
			for (int t : aff) {
				int d = valAt(p, t) - valAt(p, t - 1);
				if (d > 0) before += (long long)W[t - 1] * d;
			}
			vector<int> q = p;
			swap(q[i], q[j]);
			for (int t : aff) {
				int d = valAt(q, t) - valAt(q, t - 1);
				if (d > 0) after += (long long)W[t - 1] * d;
			}
			return after - before;
		};
		vector<int> best = perm;
		long long bestScore = scoreOf(perm);
		// seeds: ascending, descending, and random shuffles improved by SA restarts
		vector<vector<int>> seeds;
		{
			vector<int> asc = perm;
			sort(asc.begin(), asc.end(), [&](int a, int b) { return Q[a] < Q[b]; });
			seeds.push_back(asc);
			reverse(asc.begin(), asc.end());
			seeds.push_back(asc);
		}
		double timeBudget = 8.0;
		auto t0 = chrono::steady_clock::now();
		int restart = 0;
		while (chrono::duration<double>(chrono::steady_clock::now() - t0).count() < timeBudget) {
			vector<int> cur;
			if (restart < (int)seeds.size()) cur = seeds[restart];
			else { cur = best; for (int k = 0; k < N / 3; k++) swap(cur[rng() % N], cur[rng() % N]); }
			long long curScore = scoreOf(cur);
			double temp0 = 3000.0, temp1 = 0.5;
			int iters = 400000;
			for (int it = 0; it < iters; it++) {
				double temp = temp0 * pow(temp1 / temp0, (double)it / iters);
				int i = rng() % N, j = rng() % N;
				if (i == j) continue;
				if (i > j) swap(i, j);
				long long delta;
				vector<int> nxt = cur;
				if (rng() % 2) {
					delta = deltaSwap(cur, i, j);
					swap(nxt[i], nxt[j]);
				} else {
					// relocation: move element at i to position j
					int v = nxt[i];
					nxt.erase(nxt.begin() + i);
					nxt.insert(nxt.begin() + j, v);
					delta = scoreOf(nxt) - curScore;
				}
				if (delta >= 0 || uniform_real_distribution<>(0, 1)(rng) < exp(delta / temp)) {
					cur = nxt;
					curScore += delta;
					if (curScore > bestScore) { bestScore = curScore; best = cur; }
				}
			}
			restart++;
		}
		perm = best;
		answer = bestScore;
	}
	cout << answer << "\n";
	for (int i = 0; i < N; i++) {
		if (i) cout << ' ';
		cout << perm[i] + 1;
	}
	cout << "\n";
	return 0;
}
