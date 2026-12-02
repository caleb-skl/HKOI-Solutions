// NP2422 遺失的賦值 (assign)
// The unary constraints split the chain at their
// positions. On a segment with only one end fixed (or
// none), EVERY (a, b) admits an assignment: build x
// greedily outward from the fixed end (at each step, if
// x_i = a_i take x_{i+1} = b_i, else anything; backwards
// similarly, using v >= 2). On a gap of L edges with
// both ends fixed, the reachable set from the left end
// is a singleton {cur} until the first edge with
// cur != a_i, after which it is everything; so (a, b)
// fails iff the forced chain a_1 = alpha, a_i =
// b_{i-1} runs through all L edges and ends with
// b_L != beta: exactly (v - 1) * v^{L-1} bad choices.
// Answer = product over gaps of (v^{2L} - (v-1) v^{L-1})
// times v^{2 * (edges outside gaps)}, mod 1e9+7.
// Contradictory unary constraints give 0.
#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007LL;
long long modpow(long long b, long long e) {
	long long r = 1;
	b %= MOD;
	while (e) {
		if (e & 1) r = r * b % MOD;
		b = b * b % MOD;
		e >>= 1;
	}
	return r;
}
int main() {
	if (!freopen("assign.in", "r", stdin)) return 0;
	if (!freopen("assign.out", "w", stdout)) return 0;
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int T;
	if (!(cin >> T)) return 0;
	while (T--) {
		long long n, v;
		int m;
		cin >> n >> m >> v;
		map<long long, long long> fixed;
		bool bad = false;
		for (int j = 0; j < m; j++) {
			long long c, d;
			cin >> c >> d;
			auto it = fixed.find(c);
			if (it != fixed.end() && it->second != d) bad = true;
			fixed[c] = d;
		}
		if (bad) {
			cout << 0 << "\n";
			continue;
		}
		long long vm = ((v % MOD) + MOD) % MOD;
		long long ans = 1;
		long long outsideEdges = n - 1; // edges not in any gap
		long long prev = -1;
		for (auto &kv : fixed) {
			long long pos = kv.first;
			if (prev != -1) {
				long long L = pos - prev;
				outsideEdges -= L;
				long long term = (modpow(vm, 2 * L) - (vm - 1 + MOD) % MOD * modpow(vm, L - 1) % MOD + MOD) % MOD;
				ans = ans * term % MOD;
			}
			prev = pos;
		}
		ans = ans * modpow(vm, 2 * outsideEdges) % MOD;
		cout << ans << "\n";
	}
	return 0;
}
