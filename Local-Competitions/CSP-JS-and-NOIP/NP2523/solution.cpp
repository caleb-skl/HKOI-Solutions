// NP2523 樹的價值 (tree)
// Maximise sum_i mex(S_i), S_i = values in subtree i.
// Equivalent kappa-formulation (verified against brute
// force): choose kappa_i = mex(S_i); kappa is monotone
// (parent >= child), and with need(i) = sum_c need(c) +
// (kappa_i - max_c kappa_c) <= |subtree_i| the kappa
// vector is feasible iff these hold. For each node and
// each kappa, V(kappa) = max of (sum - need) over the
// subtree and H(kappa) = max need among V-optimal
// assignments; both are computed bottom-up. The merge
// state is (M, T) = (max child kappa, sum of child
// kappas - M) -> lexicographic (sumV, sumE) with
// sumE = T + sum (H_c(k_c) - k_c). Slice M of the merge
// DP only needs T <= F(M) = sum_c min(sz_c, M) - M.
// V_c is concave (checked at runtime; naive convolution
// fallback), so the kappa_c <= M convolution uses divide
// & conquer optimisation; the kappa_c > M part uses
// diagonal prefix maxima over the active diagonals only.
// Evaluation per kappa uses prefix maxima over T: for
// fixed M the candidate is constant once kappa <=
// s - Tmax(M) (swept with a heap), with a direct scan
// over the remaining tail. Answer = max_kappa V_root +
// H_root.
// Performance note: exact, but the merge is superlinear.
// On a throttled shared VM: perfect 3-ary tree n = 3280
// ~0.7 s; balanced binary / random recursive / thick
// chain (height 800) at n = 8000 ~1.5-3 s; a pure chain
// of 8000 (height 7999, outside the m <= 800 bound)
// ~7 s.
#include <bits/stdc++.h>
using namespace std;
const int NEG = -1e9;

int addv(int a, int b) { return (a == NEG || b == NEG) ? NEG : a + b; }

// sup-convolution C[t] = max_{0<=k<=min(K,t)} A[t-k] + B[k],
// B concave. Returns C and argmax interval [L,R] per t
// (two D&C passes with opposite tie-breaking).
void supconv_rec(const int* A, int TA, const int* B, int K, int TB,
                 int* C, int* arg, bool smallest, int tl, int tr, int kl, int kr) {
	if (tl > tr) return;
	int mid = (tl + tr) >> 1;
	int best = NEG, bestk = -1;
	int klo = max(kl, mid - TA), khi = min({kr, K, TB, mid});
	for (int k = klo; k <= khi; k++) {
		int a = A[mid - k];
		if (a == NEG || B[k] == NEG) continue;
		int v = a + B[k];
		if (v > best || (v == best && bestk >= 0 && (smallest ? k < bestk : k > bestk))) {
			best = v; bestk = k;
		}
	}
	C[mid] = best; arg[mid] = bestk;
	if (bestk < 0) {
		// infeasible mid: no valid bound for either side
		supconv_rec(A, TA, B, K, TB, C, arg, smallest, tl, mid - 1, kl, kr);
		supconv_rec(A, TA, B, K, TB, C, arg, smallest, mid + 1, tr, kl, kr);
		return;
	}
	supconv_rec(A, TA, B, K, TB, C, arg, smallest, tl, mid - 1, kl, bestk);
	supconv_rec(A, TA, B, K, TB, C, arg, smallest, mid + 1, tr, bestk, kr);
}
void supconv(const vector<int>& A, const vector<int>& B, int K,
             vector<int>& C, vector<int>& L, vector<int>& R) {
	int TA = (int)A.size() - 1, TB = (int)B.size() - 1;
	int N = TA + min(K, TB);
	C.assign(N + 1, NEG); L.assign(N + 1, 0); R.assign(N + 1, 0);
	vector<int> tmp(N + 1, NEG);
	supconv_rec(A.data(), TA, B.data(), K, TB, C.data(), L.data(), true, 0, N, 0, min(K, TB));
	supconv_rec(A.data(), TA, B.data(), K, TB, tmp.data(), R.data(), false, 0, N, 0, min(K, TB));
}

int main() {
	if (!freopen("tree.in", "r", stdin)) return 0;
	if (!freopen("tree.out", "w", stdout)) return 0;
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int T;
	if (!(cin >> T)) return 0;
	while (T--) {
		int n, m;
		cin >> n >> m;
		vector<vector<int>> child(n);
		for (int i = 2; i <= n; i++) {
			int p; cin >> p; --p;
			child[p].push_back(i - 1);
		}
		vector<int> order;
		order.reserve(n);
		vector<int> st = {0};
		while (!st.empty()) {
			int x = st.back(); st.pop_back();
			order.push_back(x);
			for (int c : child[x]) st.push_back(c);
		}
		vector<int> sz(n, 1);
		for (int i = n - 1; i >= 0; i--) {
			int x = order[i];
			for (int c : child[x]) sz[x] += sz[c];
		}
		vector<vector<int>> V(n), H(n);
		for (int oi = n - 1; oi >= 0; oi--) {
			int x = order[oi];
			int s = sz[x];
			V[x].assign(s + 1, NEG);
			H[x].assign(s + 1, 0);
			if (child[x].empty()) {
				V[x][0] = 0; H[x][0] = 0;
				if (s >= 1) { V[x][1] = 0; H[x][1] = 1; }
				continue;
			}
			int zmax = 0;
			for (int c : child[x]) zmax = max(zmax, sz[c]);
			// Fcur[M] = sum over merged children of
			// min(sz_c, M) - M: max reachable T in slice M.
			vector<int> Fcur(zmax + 1), Fnew(zmax + 1);
			for (int M = 0; M <= zmax; M++) Fcur[M] = -M;
			vector<vector<pair<int,int>>> dp(zmax + 1), ndp(zmax + 1);
			for (int M = 0; M <= zmax; M++) {
				dp[M].assign(max(0, Fcur[M] + 1), {NEG, NEG});
				ndp[M].assign(max(0, Fcur[M] + 1), {NEG, NEG});
			}
			dp[0][0] = {0, 0};
			int curZ = 0; // max child size merged so far
			vector<pair<int,int>> cur(s + 1);
			vector<int> activeD;
			vector<char> inActive(s + 1);
			// merge children in increasing size order: the
			// merge DP is commutative, and this keeps curZ
			// (the Part 1 slice range) small for as long as
			// possible.
			vector<int> kids = child[x];
			sort(kids.begin(), kids.end(),
			     [&](int a, int b) { return sz[a] < sz[b]; });
			for (int c : kids) {
				int sc = sz[c];
				for (int M = 0; M <= zmax; M++) {
					Fnew[M] = Fcur[M] + min(sc, M);
					ndp[M].assign(max(0, Fnew[M] + 1), {NEG, NEG});
				}
				// concavity check of V[c]
				bool concave = true;
				for (int k = 2; k <= sc; k++) {
					if (V[c][k] == NEG || V[c][k - 1] == NEG || V[c][k - 2] == NEG) continue;
					if (V[c][k] - V[c][k - 1] > V[c][k - 1] - V[c][k - 2]) { concave = false; break; }
				}
				// Part 1: kc <= M, per M slice
				for (int M = 0; M <= curZ; M++) {
					int tlim = (int)dp[M].size() - 1;
					if (tlim < 0) continue;
					vector<int> A(tlim + 1);
					bool any = false;
					for (int t = 0; t <= tlim; t++) { A[t] = dp[M][t].first; if (A[t] != NEG) any = true; }
					if (!any) continue;
					int K = min(M, sc);
					vector<int> B(K + 1);
					for (int k = 0; k <= K; k++) B[k] = V[c][k];
					vector<int> C, L, R;
					if (concave) {
						supconv(A, B, K, C, L, R);
					} else {
						int N = tlim + K;
						C.assign(N + 1, NEG); L.assign(N + 1, -1); R.assign(N + 1, -1);
						for (int t = 0; t <= N; t++) {
							for (int k = max(0, t - tlim); k <= min(K, t); k++) {
								if (A[t - k] == NEG || B[k] == NEG) continue;
								int v = A[t - k] + B[k];
								if (v > C[t]) { C[t] = v; L[t] = R[t] = k; }
								else if (v == C[t]) R[t] = k;
							}
						}
					}
					int tmax = min((int)C.size(), (int)ndp[M].size());
					for (int t = 0; t < tmax; t++) {
						if (C[t] == NEG) continue;
						int bestE = NEG;
						for (int k = max(0, L[t]); k <= R[t]; k++) {
							int tt = t - k;
							if (tt < 0 || tt > tlim) continue;
							if (dp[M][tt].first == NEG) continue;
							if (dp[M][tt].first + B[k] != C[t]) continue;
							bestE = max(bestE, addv(dp[M][tt].second, H[c][k]));
						}
						if (bestE == NEG) continue;
						auto& cell = ndp[M][t];
						pair<int,int> cand = {C[t], bestE};
						if (cand > cell) cell = cand;
					}
				}
				// Part 2: kc > M via diagonal prefix maxima
				// cur[D] = best (sv, se + M) over M' < kc on
				// diagonal D = T + M'; only active diagonals
				// are iterated.
				fill(cur.begin(), cur.end(), make_pair(NEG, NEG));
				activeD.clear();
				for (int kc = 1; kc <= sc; kc++) {
					int Madd = kc - 1;
					if (Madd <= curZ) {
						for (int t = 0; t < (int)dp[Madd].size(); t++) {
							if (dp[Madd][t].first == NEG) continue;
							int D = t + Madd;
							pair<int,int> cand = {dp[Madd][t].first, addv(dp[Madd][t].second, Madd)};
							if (cand > cur[D]) {
								if (cur[D].first == NEG && !inActive[D]) {
									inActive[D] = 1;
									activeD.push_back(D);
								}
								cur[D] = cand;
							}
						}
					}
					if (V[c][kc] == NEG) continue;
					int ec = H[c][kc] - kc;
					int dlim = (int)ndp[kc].size() - 1;
					for (int D : activeD) {
						if (D > dlim) continue;
						auto& cell = ndp[kc][D];
						pair<int,int> cand = {addv(cur[D].first, V[c][kc]), addv(cur[D].second, ec)};
						if (cand.first != NEG && cand > cell) cell = cand;
					}
				}
				for (int D : activeD) inActive[D] = 0;
				curZ = max(curZ, sc);
				Fcur.swap(Fnew);
				dp.swap(ndp);
			}
			// evaluate V[x], H[x]
			vector<vector<pair<int,int>>> pref(zmax + 1);
			vector<int> Tmax(zmax + 1, -1);
			for (int M = 0; M <= zmax; M++) {
				pref[M].assign(dp[M].size(), {NEG, NEG});
				for (int t = 0; t < (int)dp[M].size(); t++) {
					pref[M][t] = dp[M][t];
					if (t > 0 && pref[M][t - 1] > pref[M][t]) pref[M][t] = pref[M][t - 1];
					if (dp[M][t].first != NEG) Tmax[M] = t;
				}
			}
			vector<pair<int,int>> bestPair(s + 1, {NEG, NEG});
			// tail: kappa > s - Tmax(M): tlim = s - kappa
			for (int M = 0; M <= zmax; M++) {
				if (Tmax[M] < 0) continue;
				for (int kappa = max(M, s - Tmax[M] + 1); kappa <= s; kappa++) {
					auto pr = pref[M][s - kappa];
					if (pr.first == NEG) continue;
					pair<int,int> cand = {M + pr.first, pr.second};
					if (cand > bestPair[kappa]) bestPair[kappa] = cand;
				}
			}
			// full range: kappa in [M, s - Tmax(M)], candidate
			// constant = (M + pref[M][Tmax(M)]); heap sweep
			using Node = tuple<int,int,int>; // (val, se, expiry)
			priority_queue<Node> heap;
			for (int kappa = 0; kappa <= s; kappa++) {
				if (kappa <= zmax && Tmax[kappa] >= 0) {
					int expiry = s - Tmax[kappa];
					if (kappa <= expiry) {
						auto pr = pref[kappa][Tmax[kappa]];
						if (pr.first != NEG)
							heap.emplace(kappa + pr.first, pr.second, expiry);
					}
				}
				while (!heap.empty() && get<2>(heap.top()) < kappa) heap.pop();
				if (!heap.empty()) {
					pair<int,int> cand = {get<0>(heap.top()), get<1>(heap.top())};
					if (cand > bestPair[kappa]) bestPair[kappa] = cand;
				}
			}
			for (int kappa = 0; kappa <= s; kappa++) {
				V[x][kappa] = bestPair[kappa].first;
				H[x][kappa] = (bestPair[kappa].first == NEG) ? 0
					: min(s, kappa + bestPair[kappa].second);
			}
		}
		int ans = 0;
		for (int k = 0; k <= sz[0]; k++)
			if (V[0][k] != NEG) ans = max(ans, V[0][k] + H[0][k]);
		cout << ans << "\n";
	}
	return 0;
}
