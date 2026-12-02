// NP2213 - Star War (galaxy)
// The answer after each operation is YES iff every vertex
// has exactly one available outgoing wormhole: continuous
// shuttle for all vertices is required anyway, and with
// out-degree 1 everywhere, following the unique outgoing
// edges must eventually repeat a vertex, giving the
// infinite walk (counterattack) for free.
//
// Maintaining all out-degrees under vertex operations
// (destroy/repair ALL incoming wormholes of a vertex) is
// done with randomised hashing: give each vertex x two
// random 64-bit values h1[x], h2[x] and maintain
// H = sum over available edges (x -> y) of h[x]. Then
// H == sum_x h[x] for both hashes iff every out-degree is
// 1, with overwhelming probability.
//
// Vertex operations are O(1) with version stamps. For a
// destination d, ver[d] counts its vertex operations and
// nodeDead[d] is the state they imposed. An edge's own
// last individual operation is stamped with the version
// of its destination at that time; the edge's effective
// state is its individual state if the stamp matches the
// destination's current version, else nodeDead[d]. For
// each destination we keep the hash sum of sources over
// all incoming edges (static), over currently available
// incoming edges, and over the current-version
// individually-available incoming edges, so a vertex
// operation adjusts H by a single difference.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!freopen("galaxy.in", "r", stdin)) return 0;
	freopen("galaxy.out", "w", stdout);
	int n, m;
	if (!(cin >> n >> m)) return 0;
	vector<int> esrc(m), edst(m);
	unordered_map<long long, int> idOf;
	idOf.reserve(m * 2);
	vector<vector<int>> inEdges(n + 1);
	for (int i = 0; i < m; i++) {
		int u, v; cin >> u >> v;
		esrc[i] = u; edst[i] = v;
		idOf[((long long)u << 32) | (unsigned)v] = i;
		inEdges[v].push_back(i);
	}
	mt19937_64 rng(0x9E3779B97F4A7C15ULL);
	vector<unsigned long long> h1(n + 1), h2(n + 1);
	unsigned long long tot1 = 0, tot2 = 0;
	for (int i = 1; i <= n; i++) {
		h1[i] = rng(); h2[i] = rng();
		tot1 += h1[i]; tot2 += h2[i];
	}
	vector<unsigned long long> sumAll1(n + 1, 0), sumAll2(n + 1, 0);
	vector<unsigned long long> alive1(n + 1, 0), alive2(n + 1, 0);
	vector<unsigned long long> cur1(n + 1, 0), cur2(n + 1, 0);
	for (int d = 1; d <= n; d++) {
		for (int e : inEdges[d]) {
			sumAll1[d] += h1[esrc[e]];
			sumAll2[d] += h2[esrc[e]];
		}
		alive1[d] = sumAll1[d];
		alive2[d] = sumAll2[d];
	}
	unsigned long long H1 = 0, H2 = 0;
	for (int e = 0; e < m; e++) { H1 += h1[esrc[e]]; H2 += h2[esrc[e]]; }
	vector<int> ver(n + 1, 0);
	vector<char> nodeDead(n + 1, 0);
	vector<int> eVer(m, 0);
	vector<char> eDead(m, 0);
	int q; cin >> q;
	string out;
	out.reserve(q * 4);
	for (int i = 0; i < q; i++) {
		int t; cin >> t;
		if (t == 1 || t == 3) {
			int u, v; cin >> u >> v;
			int e = idOf[((long long)u << 32) | (unsigned)v];
			int d = v;
			bool makeDead = (t == 1);
			// effective state flips (guaranteed by the statement)
			if (makeDead) {
				H1 -= h1[u]; H2 -= h2[u];
				alive1[d] -= h1[u]; alive2[d] -= h2[u];
			} else {
				H1 += h1[u]; H2 += h2[u];
				alive1[d] += h1[u]; alive2[d] += h2[u];
			}
			// current-version contribution: before / after
			bool wasCur = (eVer[e] == ver[d]) && !eDead[e];
			bool nowCur = !makeDead;
			if (wasCur && !nowCur) { cur1[d] -= h1[u]; cur2[d] -= h2[u]; }
			if (!wasCur && nowCur) { cur1[d] += h1[u]; cur2[d] += h2[u]; }
			eVer[e] = ver[d];
			eDead[e] = makeDead;
		} else {
			int d; cin >> d;
			if (t == 2) {
				H1 -= alive1[d]; H2 -= alive2[d];
				alive1[d] = 0; alive2[d] = 0;
				nodeDead[d] = 1;
			} else {
				H1 += sumAll1[d] - alive1[d];
				H2 += sumAll2[d] - alive2[d];
				alive1[d] = sumAll1[d];
				alive2[d] = sumAll2[d];
				nodeDead[d] = 0;
			}
			ver[d]++;
			cur1[d] = 0; cur2[d] = 0;
		}
		out += (H1 == tot1 && H2 == tot2) ? "YES\n" : "NO\n";
	}
	cout << out;
	return 0;
}
