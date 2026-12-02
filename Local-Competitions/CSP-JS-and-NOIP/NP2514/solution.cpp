// NP2514 員工招聘 (employ)
// Count permutations of the applicants such that the
// interview process hires at least m people, modulo
// 998244353. Day d has fixed difficulty s_d; the applicant
// interviewed on day d gives up if the number of previous
// non-hires is >= c_i, otherwise is hired iff s_d = 1.
//
// Blocks: the non-hire days split the calendar into blocks,
// block beta being the days with exactly beta previous
// non-hires; it ends with the (beta+1)-th non-hire day. An
// H-day (hire) in block beta needs an applicant with c > beta
// (an A-slot); a Q-day (s_d = 1, applicant gives up) in block
// beta needs c <= beta (a B-slot); an s_d = 0 day is a free
// slot taking anyone (Z! bijections at the end).
//
// Sweep beta upward, simultaneously finalising blocks and
// processing applicants in increasing c: when block beta is
// finalised, applicants with c = beta have just become
// available; they may take A-slots of earlier blocks
// (falling-factorial choices), and the block's B-slot, if
// any, must go to a still-unassigned processed applicant.
// Sentinel zero days appended after the real days finalise
// the trailing blocks and the remaining applicant groups.
// State (block-start day d, beta, A-slots taken a); the
// unassigned processed count is derived:
// u = #{c_i <= beta} - a - (beta - Z(d)).
#include <bits/stdc++.h>
using namespace std;
const int MOD = 998244353;
int addmod(int a, int b) { int s = a + b; return s >= MOD ? s - MOD : s; }
int submod(int a, int b) { int s = a - b; return s < 0 ? s + MOD : s; }
int mulmod(long long a, long long b) { return int(a * b % MOD); }
int main() {
	if (!freopen("employ.in", "r", stdin)) return 0;
	if (!freopen("employ.out", "w", stdout)) return 0;
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, m;
	if (!(cin >> n >> m)) return 0;
	string ss; cin >> ss;
	vector<int> c(n);
	for (int i = 0; i < n; i++) cin >> c[i];
	int Zreal = 0;
	for (char ch : ss) if (ch == '0') Zreal++;
	int N3 = 3 * n + 3; // n real days + (2n+3) sentinel zero days
	vector<int> s(N3, 0);
	for (int i = 0; i < n; i++) s[i] = ss[i] - '0';
	// factorials and inverse factorials
	vector<int> fact(N3 + 2), invFact(N3 + 2);
	fact[0] = 1;
	for (int i = 1; i <= N3 + 1; i++) fact[i] = mulmod(fact[i - 1], i);
	{
		long long a = fact[N3 + 1], r = 1, e = MOD - 2;
		while (e) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; }
		invFact[N3 + 1] = int(r);
		for (int i = N3 + 1; i >= 1; i--) invFact[i - 1] = mulmod(invFact[i], i);
	}
	auto Cnk = [&](int N, int K) -> int {
		if (K < 0 || K > N) return 0;
		return mulmod(fact[N], mulmod(invFact[K], invFact[N - K]));
	};
	// applicants by c value; P[x] = #{c_i < x}
	vector<int> cnt(N3 + 2, 0);
	for (int v : c) cnt[v]++;
	vector<int> P(N3 + 3, 0);
	for (int x = 1; x <= N3 + 2; x++) P[x] = P[x - 1] + cnt[x - 1];
	// Zpref[d] = #zero days among the first d days
	vector<int> Zpref(N3 + 1, 0);
	for (int d = 0; d < N3; d++) Zpref[d + 1] = Zpref[d] + (s[d] == 0);
	// firstZero[d] = first index >= d with s == 0 (sentinels guarantee one < N3)
	vector<int> firstZero(N3 + 1, N3);
	for (int d = N3 - 1; d >= 0; d--) firstZero[d] = (s[d] == 0 ? d : firstZero[d + 1]);
	// lastZeroLE[y] = largest index <= y with s == 0, or -1
	vector<int> lastZeroLE(N3, -1);
	for (int i = 0; i < N3; i++) lastZeroLE[i] = (s[i] == 0 ? i : (i ? lastZeroLE[i - 1] : -1));
	vector<vector<int>> cur(N3 + 1), nxt(N3 + 1);
	cur[0] = vector<int>(1, 1);
	long long answer = 0;
	for (int beta = 0; beta <= N3; beta++) {
		// terminal slices: all days consumed at this layer
		if (!cur[N3].empty()) {
			int hires = N3 - beta;
			if (hires >= m && hires < (int)cur[N3].size() && cur[N3][hires])
				answer += (long long)cur[N3][hires] * fact[Zreal] % MOD;
			cur[N3].clear();
		}
		bool anyLeft = false;
		for (int d = 0; d < N3; d++) if (!cur[d].empty()) { anyLeft = true; break; }
		if (!anyLeft) break;
		// Step 1: group convolution (applicants with c == beta) per slice
		vector<vector<int>> G(N3 + 1);
		int g = cnt[beta];
		for (int d = 0; d <= N3; d++) if (!cur[d].empty()) {
			int h = d - beta;
			if (h < 0) continue;
			int amax = (int)cur[d].size() - 1;
			vector<int> out(min(h, amax + g) + 1, 0);
			for (int a = 0; a <= amax; a++) if (cur[d][a]) {
				int avail = h - a, kmax = min(g, avail);
				for (int k = 0; k <= kmax; k++) {
					int w = mulmod(Cnk(g, k), mulmod(fact[avail], invFact[avail - k]));
					out[a + k] = (out[a + k] + (long long)cur[d][a] * w) % MOD;
				}
			}
			G[d] = move(out);
		}
		// Step 2a: zero-ending (block ends at the first zero day >= d)
		for (int d = 0; d <= N3; d++) if (!G[d].empty()) {
			int t = firstZero[d] + 1;
			if (t > N3) continue;
			if ((int)nxt[t].size() < (int)G[d].size()) nxt[t].resize(G[d].size(), 0);
			for (int a = 0; a < (int)G[d].size(); a++) if (G[d][a])
				nxt[t][a] = addmod(nxt[t][a], G[d][a]);
		}
		// Step 2b: Q-endings, prefix sums over source day d per a-index
		int amaxAll = 0;
		for (int d = 0; d <= N3; d++) amaxAll = max(amaxAll, (int)G[d].size());
		if (amaxAll) {
			vector<int> S0(amaxAll, 0), S1(amaxAll, 0);
			queue<int> window;
			long long base = (long long)P[beta + 1] - beta; // u'(a) = base - a + Zpref[d]
			for (int dp1 = 1; dp1 <= N3; dp1++) {
				int dadd = dp1 - 1;
				if (!G[dadd].empty()) {
					window.push(dadd);
					for (int a = 0; a < (int)G[dadd].size(); a++) if (G[dadd][a]) {
						S0[a] = addmod(S0[a], G[dadd][a]);
						S1[a] = (S1[a] + (long long)G[dadd][a] * Zpref[dadd]) % MOD;
					}
				}
				int low = (dp1 - 2 >= 0 ? lastZeroLE[dp1 - 2] : -1) + 1;
				while (!window.empty() && window.front() < low) {
					int drem = window.front(); window.pop();
					for (int a = 0; a < (int)G[drem].size(); a++) if (G[drem][a]) {
						S0[a] = submod(S0[a], G[drem][a]);
						S1[a] = (S1[a] - (long long)G[drem][a] * Zpref[drem]) % MOD;
						if (S1[a] < 0) S1[a] += MOD;
					}
				}
				if (s[dp1 - 1] != 1) continue;
				if ((int)nxt[dp1].size() < amaxAll) nxt[dp1].resize(amaxAll, 0);
				for (int a = 0; a < amaxAll; a++) {
					if (!S0[a] && !S1[a]) continue;
					long long add = ((base - a) % MOD + MOD) % MOD * S0[a] + S1[a];
					nxt[dp1][a] = (nxt[dp1][a] + add) % MOD;
				}
			}
		}
		cur.swap(nxt);
		for (auto &v : nxt) v.clear();
	}
	cout << answer % MOD << "\n";
	return 0;
}
