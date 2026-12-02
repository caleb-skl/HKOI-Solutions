// S263 Set
// Cards are vectors over Z_3^L (A=0, B=1, C=2). A valid set is a triple whose
// coordinate sum is 0 mod 3. A complete deck contains every vector once; its
// coordinate sum is 0 mod 3, so the input can only be won if its own sum is
// 0 mod 3 per coordinate (guaranteed by the statement).
//
// Approach:
//  1. Take constant triples (v, v, v) out of the input counts, leaving the
//     reduced count vector c' with entries in {0, 1, 2}.
//  2. Add M complete decks (M = 1 first). The remaining task is an exact
//     cover of the count vector c' + M by zero-sum triples, solved by a
//     backtracking search that always branches on a scarcest point
//     (preferring points that still hold input cards) and tries partners in
//     scarcest-first order. Randomised restarts and larger M are fallbacks.
//
// Experiments (ILP over line-type variables, and this search) support the
// conjecture that one extra deck always suffices for a reduced instance:
// verified exhaustively for L = 2 (all 729 reduced count vectors) and on
// hundreds of random instances for L = 3, 4, 5.
#include <bits/stdc++.h>
using namespace std;

int L, P;
vector<array<int, 9>> digs;
vector<int> negT;
int addp2(int a, int b) {
	int r = 0, m = 1;
	for (int i = 0; i < L; i++) { r += ((digs[a][i] + digs[b][i]) % 3) * m; m *= 3; }
	return r;
}
int negp2(int a) {
	int r = 0, m = 1;
	for (int i = 0; i < L; i++) { r += ((3 - digs[a][i]) % 3) * m; m *= 3; }
	return r;
}

vector<int> cnt;
vector<int> isDeck; // 1 if the point holds no reduced input card
vector<array<int, 3>> sol;
long long nodes, nodeCap;
mt19937 rng;

bool dfs() {
	if (++nodes > nodeCap) return false;
	int v = -1;
	for (int i = 0; i < P; i++)
		if (cnt[i] > 0 && (v < 0 || cnt[i] < cnt[v] || (cnt[i] == cnt[v] && isDeck[v] && !isDeck[i]))) v = i;
	if (v < 0) return true;
	struct Cand { int u, w, score; };
	vector<Cand> cs;
	cs.reserve(64);
	for (int u = 0; u < P; u++) {
		if (u == v || cnt[u] == 0) continue;
		int w = addp2(negT[v], negT[u]);
		if (w == u || w == v || cnt[w] == 0) continue;
		if (u > w) continue;
		cs.push_back({u, w, cnt[u] + cnt[w]});
	}
	shuffle(cs.begin(), cs.end(), rng);
	stable_sort(cs.begin(), cs.end(), [](const Cand& a, const Cand& b) { return a.score < b.score; });
	for (auto& c : cs) {
		cnt[v]--; cnt[c.u]--; cnt[c.w]--;
		sol.push_back({v, c.u, c.w});
		if (dfs()) return true;
		sol.pop_back();
		cnt[v]++; cnt[c.u]++; cnt[c.w]++;
		if (nodes > nodeCap) return false;
	}
	if (cnt[v] >= 3) {
		cnt[v] -= 3;
		sol.push_back({v, v, v});
		if (dfs()) return true;
		sol.pop_back();
		cnt[v] += 3;
	}
	return false;
}

string cardStr(int p) {
	string s;
	for (int i = 0; i < L; i++) s.push_back(char('A' + digs[p][i]));
	return s;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N >> L)) return 0;
	P = 1;
	for (int i = 0; i < L; i++) P *= 3;
	digs.assign(P, {});
	for (int p = 0; p < P; p++) { int x = p; for (int i = 0; i < L; i++) { digs[p][i] = x % 3; x /= 3; } }
	negT.assign(P, 0);
	for (int p = 0; p < P; p++) negT[p] = negp2(p);
	vector<int> c(P, 0);
	for (int i = 0; i < N; i++) {
		string s; cin >> s;
		int p = 0, m = 1;
		for (int k = 0; k < L; k++) { p += (s[k] - 'A') * m; m *= 3; }
		c[p]++;
	}
	vector<array<int, 3>> out;
	// constant triples from the raw input
	vector<int> cred(P);
	for (int p = 0; p < P; p++) {
		for (int t = 0; t < c[p] / 3; t++) out.push_back({p, p, p});
		cred[p] = c[p] % 3;
	}
	rng.seed(20261201);
	int answerM = -1;
	if (accumulate(cred.begin(), cred.end(), 0) == 0) {
		answerM = 0; // input already partitions into constant triples
	} else {
		for (int M = 1; M <= 3 && answerM < 0; M++) {
			for (int attempt = 0; attempt < 12 && answerM < 0; attempt++) {
				cnt.assign(P, 0);
				isDeck.assign(P, 0);
				for (int p = 0; p < P; p++) { cnt[p] = cred[p] + M; isDeck[p] = (cred[p] == 0); }
				sol.clear();
				nodes = 0;
				nodeCap = 3000000LL; // per attempt
				if (dfs()) {
					answerM = M;
					out.insert(out.end(), sol.begin(), sol.end());
				}
			}
		}
	}
	cout << answerM << ' ' << out.size() << "\n";
	for (auto& t : out) cout << cardStr(t[0]) << ' ' << cardStr(t[1]) << ' ' << cardStr(t[2]) << "\n";
	return 0;
}
