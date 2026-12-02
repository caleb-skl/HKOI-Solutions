// PL21F - Furthest Travel
// Count sequences r_0..r_T in a tree where each r_i is
// a furthest node from r_{i-1}. Facts (verified against
// brute force on hundreds of random trees):
//  * Every furthest node is peripheral (eccentricity =
//    diameter D).
//  * Project each node onto a diameter path
//    A = p_0, ..., p_D = B: with distA, distB known,
//    the projection index is i = (distA - distB + D)/2
//    and the height is h = distA - i. A node is
//    peripheral iff h = min(i, D - i).
//  * Peripheral classes by projection: L (2i < D),
//    R (2i > D), C (2i = D). Partners of an L node are
//    exactly R + C; of an R node exactly L + C; of a C
//    node exactly L + R + (C outside its own branch at
//    the centre p_{D/2}) -- two C nodes in the same
//    branch are closer than D.
//  * The furthest set of ANY node depends only on its
//    projection side: side A -> R + C, side B -> L + C,
//    centre -> L + R + C minus its own branch's C part.
// Hence per-node walk counts on peripheral classes obey
// a linear recurrence: with l = |L|, r = |R|, centre
// branches grouped by their peripheral count sigma
// (m_sigma branches, w_sigma total nodes in them),
// S_C = sum sigma * m_sigma * F_sigma:
//   fL' = r*fR + S_C
//   fR' = l*fL + S_C
//   F_sigma' = l*fL + r*fR + S_C - sigma*F_sigma
// The matrix has size 2 + (#distinct sigma) <= 2 +
// sqrt(2N); raise it to T - 1 and combine with the
// start-class counts.
#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007LL;

vector<int> bfsDist(const vector<vector<int>>& adj, int src, vector<int>* parentOut = nullptr) {
	int n = (int)adj.size();
	vector<int> dist(n, -1), parent(n, -1);
	queue<int> q;
	dist[src] = 0;
	q.push(src);
	while (!q.empty()) {
		int u = q.front(); q.pop();
		for (int w : adj[u]) if (dist[w] < 0) {
			dist[w] = dist[u] + 1;
			parent[w] = u;
			q.push(w);
		}
	}
	if (parentOut) *parentOut = parent;
	return dist;
}

using Matrix = vector<vector<long long>>;
Matrix mulMat(const Matrix& A, const Matrix& B) {
	int d = (int)A.size();
	Matrix C(d, vector<long long>(d, 0));
	for (int i = 0; i < d; i++)
		for (int k = 0; k < d; k++) if (A[i][k])
			for (int j = 0; j < d; j++) if (B[k][j]) {
				C[i][j] = (C[i][j] + A[i][k] * B[k][j]) % MOD;
			}
	return C;
}
vector<long long> mulMatVec(const Matrix& A, const vector<long long>& v) {
	int d = (int)A.size();
	vector<long long> out(d, 0);
	for (int i = 0; i < d; i++) {
		__int128 s = 0;
		for (int j = 0; j < d; j++) s += (__int128)A[i][j] * v[j];
		out[i] = (long long)(s % MOD);
	}
	return out;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	vector<vector<int>> adj(N);
	for (int i = 0; i < N - 1; i++) {
		int x, y;
		cin >> x >> y;
		--x; --y;
		adj[x].push_back(y);
		adj[y].push_back(x);
	}
	long long T;
	cin >> T;
	// diameter endpoints and path
	auto dist0 = bfsDist(adj, 0);
	int A = (int)(max_element(dist0.begin(), dist0.end()) - dist0.begin());
	vector<int> parentA;
	auto distA = bfsDist(adj, A, &parentA);
	int B = (int)(max_element(distA.begin(), distA.end()) - distA.begin());
	auto distB = bfsDist(adj, B);
	int D = distA[B];
	vector<int> path;
	for (int cur = B; ; cur = parentA[cur]) {
		path.push_back(cur);
		if (cur == A) break;
	}
	reverse(path.begin(), path.end()); // A .. B
	vector<int> idx(N), hgt(N);
	vector<char> periph(N);
	long long lCnt = 0, rCnt = 0, nA = 0, nB = 0;
	for (int v = 0; v < N; v++) {
		int i = (distA[v] - distB[v] + D) / 2;
		idx[v] = i;
		hgt[v] = distA[v] - i;
		periph[v] = (hgt[v] == min(i, D - i));
		if (2 * i < D) { nA++; if (periph[v]) lCnt++; }
		else if (2 * i > D) { nB++; if (periph[v]) rCnt++; }
	}
	// centre branches (only when D even)
	vector<long long> sigmas;             // distinct sigma > 0
	map<long long, long long> mOf, wOf;   // sigma -> branch count, total branch nodes
	long long nC0 = 0;                    // centre starts whose branch has no C nodes, plus centre itself
	if (D % 2 == 0) {
		int ctr = path[D / 2];
		nC0 = 1;
		int pPrev = (D >= 2) ? path[D / 2 - 1] : -1;
		int pNext = (D >= 2) ? path[D / 2 + 1] : -1;
		vector<char> seen(N, 0);
		seen[ctr] = 1;
		for (int nb : adj[ctr]) {
			if (nb == pPrev || nb == pNext || seen[nb]) continue;
			// collect the branch
			vector<int> comp;
			vector<int> stack = {nb};
			seen[nb] = 1;
			while (!stack.empty()) {
				int u = stack.back(); stack.pop_back();
				comp.push_back(u);
				for (int w : adj[u]) if (!seen[w]) { seen[w] = 1; stack.push_back(w); }
			}
			long long s = 0;
			for (int u : comp) if (hgt[u] == D / 2) s++; // peripheral centre nodes
			if (s == 0) nC0 += (long long)comp.size();
			else { mOf[s]++; wOf[s] += (long long)comp.size(); }
		}
		for (auto& kv : mOf) sigmas.push_back(kv.first);
	}
	int d = (int)sigmas.size();
	int dim = 2 + d;
	Matrix M(dim, vector<long long>(dim, 0));
	// state: [fL, fR, F_{sigma_1..sigma_d}]
	M[0][1] = rCnt % MOD;
	M[1][0] = lCnt % MOD;
	for (int j = 0; j < d; j++) {
		long long coef = (sigmas[j] % MOD) * (mOf[sigmas[j]] % MOD) % MOD; // sigma * m_sigma
		M[0][2 + j] = coef;
		M[1][2 + j] = coef;
	}
	for (int j = 0; j < d; j++) {
		int row = 2 + j;
		M[row][0] = lCnt % MOD;
		M[row][1] = rCnt % MOD;
		for (int j2 = 0; j2 < d; j2++) {
			long long coef = (sigmas[j2] % MOD) * (mOf[sigmas[j2]] % MOD) % MOD;
			M[row][2 + j2] = coef;
		}
		M[row][2 + j] = (M[row][2 + j] - sigmas[j] % MOD + MOD) % MOD;
	}
	// x = M^(T-1) * (1, ..., 1) by binary exponentiation
	Matrix resMat(dim, vector<long long>(dim, 0));
	for (int i = 0; i < dim; i++) resMat[i][i] = 1;
	Matrix base = M;
	long long e = T - 1;
	while (e > 0) {
		if (e & 1LL) resMat = mulMat(base, resMat);
		base = mulMat(base, base);
		e >>= 1LL;
	}
	vector<long long> vec = mulMatVec(resMat, vector<long long>(dim, 1));
	long long fL = vec[0], fR = vec[1];
	long long SC = 0;
	for (int j = 0; j < d; j++) {
		long long coef = (sigmas[j] % MOD) * (mOf[sigmas[j]] % MOD) % MOD;
		SC = (SC + coef * vec[2 + j]) % MOD;
	}
	long long gA = (rCnt % MOD * fR + SC) % MOD;
	long long gB = (lCnt % MOD * fL + SC) % MOD;
	long long gCtr = (lCnt % MOD * fL + rCnt % MOD * fR + SC) % MOD;
	__int128 ans = 0;
	ans += (__int128)(nA % MOD) * gA;
	ans += (__int128)(nB % MOD) * gB;
	if (D % 2 == 0) {
		ans += (__int128)(nC0 % MOD) * gCtr;
		for (int j = 0; j < d; j++) {
			long long w = wOf[sigmas[j]] % MOD;
			ans += (__int128)w * gCtr;
			ans -= (__int128)w * (sigmas[j] % MOD) % MOD * vec[2 + j];
		}
	}
	long long out = (long long)(ans % MOD);
	if (out < 0) out += MOD;
	cout << out << "\n";
	return 0;
}
