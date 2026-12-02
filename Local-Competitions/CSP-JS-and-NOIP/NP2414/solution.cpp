// NP2414 擂台遊戲 (arena)
// Possible-winner analysis per bracket block. For a
// player x in a block define need(x) = the minimum
// ability with which x can still win the block (other
// free abilities chosen favourably). x's own ability
// only matters when x is host (needs a_x >= round), so
// need is monotone and a real x can win iff need(x) <=
// a_x; free x can win iff need(x) < infinity.
// Block summary: sumReal[t] = sum of seed numbers of
// real possible winners with capped ability t =
// min(a_x, K); sumFree = sum of seed numbers of free
// possible winners; minFreeNeed = their minimum need.
// Combine at round s with draw d (host = left half if
// d = 0, right half if d = 1, since left seeds are
// smaller): the host side keeps its possible winners
// but real ones with t < s drop out and free needs rise
// to at least s; the other side survives wholesale iff
// the host side has a possible winner whose actual
// ability can be < s (min low < s), else it is empty.
// Queries are prefixes c: sweep c upward over a segment
// tree on [1, 2^K], flipping leaf c from free to real;
// the answer for c is the total of node [1, 2^k],
// k = ceil(log2 c).
#include <bits/stdc++.h>
using namespace std;
const int INF = 1e9;
int Kglob;

struct Node {
	long long sr[18];
	long long sumFree;
	int minFreeNeed;
	Node() : sumFree(0), minFreeNeed(INF) { memset(sr, 0, sizeof(sr)); }
	long long tot() const {
		long long s = sumFree;
		for (int t = 0; t <= Kglob; t++) s += sr[t];
		return s;
	}
	int minLowReal() const {
		for (int t = 0; t <= Kglob; t++) if (sr[t] > 0) return t;
		return INF;
	}
	int minLow() const { return min(minLowReal(), minFreeNeed); }
};

Node hostFilter(Node b, int s) {
	for (int t = 0; t < s && t <= Kglob; t++) b.sr[t] = 0;
	if (b.sumFree > 0) b.minFreeNeed = max(b.minFreeNeed, s);
	return b;
}

Node combineNodes(const Node &L, const Node &R, int s, int d) {
	Node left, right;
	if (d == 0) {
		int lowL = L.minLow();
		left = hostFilter(L, s);
		right = (lowL < s) ? R : Node();
	} else {
		int lowR = R.minLow();
		right = hostFilter(R, s);
		left = (lowR < s) ? L : Node();
	}
	Node res;
	for (int t = 0; t <= Kglob; t++) res.sr[t] = left.sr[t] + right.sr[t];
	res.sumFree = left.sumFree + right.sumFree;
	res.minFreeNeed = min(left.minFreeNeed, right.minFreeNeed);
	return res;
}

int main() {
	if (!freopen("arena.in", "r", stdin)) return 0;
	if (!freopen("arena.out", "w", stdout)) return 0;
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, m;
	if (!(cin >> n >> m)) return 0;
	vector<int> aprime(n + 1);
	for (int i = 1; i <= n; i++) cin >> aprime[i];
	vector<int> queries(m);
	for (int i = 0; i < m; i++) cin >> queries[i];
	int K = 0;
	while ((1 << K) < n) K++;
	Kglob = K;
	int SZ = 1 << K;
	// dval[R][G], R = 1..K, G = 1..2^(K-R)
	vector<vector<int>> dval(K + 1);
	for (int R = 1; R <= K; R++) {
		string s;
		cin >> s;
		dval[R].assign((size_t)(1 << (K - R)) + 1, 0);
		for (size_t g = 1; g < dval[R].size() && g <= s.size(); g++)
			dval[R][g] = (s[g - 1] == '1') ? 1 : 0;
	}
	int T;
	cin >> T;
	vector<array<int, 4>> Xs(T);
	for (int t = 0; t < T; t++)
		for (int j = 0; j < 4; j++) cin >> Xs[t][j];

	// segment tree over [1, SZ]; tree[1] is the root.
	vector<Node> base(2 * SZ);
	auto nodeCombine = [&](int idx) {
		int depth = 31 - __builtin_clz((unsigned)idx);
		int segSize = SZ >> depth;
		int s = 0;
		while ((1 << s) < segSize) s++;
		int L = (idx - (1 << depth)) * segSize + 1;
		int G = (L - 1) / segSize + 1;
		return combineNodes(base[idx * 2], base[idx * 2 + 1], s, dval[s][G]);
	};
	// pristine all-free tree (dataset independent)
	for (int x = 1; x <= SZ; x++) {
		Node &nd = base[SZ + x - 1];
		nd.sumFree = x;
		nd.minFreeNeed = 0;
	}
	for (int idx = SZ - 1; idx >= 1; idx--) base[idx] = nodeCombine(idx);

	// queries grouped by c
	vector<vector<int>> queriesAt(n + 1);
	int maxC = 0;
	for (int j = 0; j < m; j++) {
		queriesAt[queries[j]].push_back(j);
		maxC = max(maxC, queries[j]);
	}

	vector<Node> tree(2 * SZ);
	vector<long long> A(m);
	for (int tc = 0; tc < T; tc++) {
		tree = base; // copy pristine tree
		int swept = 0;
		for (int c = 1; c <= maxC; c++) {
			// flip leaf c to real (c <= n always since c_i <= n)
			int a = aprime[c] ^ Xs[tc][c % 4];
			int ahat = min(a, K);
			int idx = SZ + c - 1;
			tree[idx] = Node();
			tree[idx].sr[ahat] = c;
			for (idx >>= 1; idx >= 1; idx >>= 1) {
				int depth = 31 - __builtin_clz((unsigned)idx);
				int segSize = SZ >> depth;
				int s = 0;
				while ((1 << s) < segSize) s++;
				int L = (idx - (1 << depth)) * segSize + 1;
				int G = (L - 1) / segSize + 1;
				tree[idx] = combineNodes(tree[idx * 2], tree[idx * 2 + 1], s, dval[s][G]);
				if (idx == 1) break;
			}
			swept = c;
			for (int j : queriesAt[c]) {
				int k = 0;
				while ((1 << k) < c) k++;
				int nodeIdx = 1 << (K - k);
				A[j] = tree[nodeIdx].tot();
			}
		}
		(void)swept;
		long long out = 0;
		for (int j = 0; j < m; j++) out ^= (long long)(j + 1) * A[j];
		cout << out << "\n";
	}
	return 0;
}
