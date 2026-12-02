// NP2314 種樹 (tree)
// In a tree the planted set is always connected, so
// every plot joins through its parent on the path to
// plot 1: planting orders are exactly the heap
// orderings of the rooted tree. For a candidate total
// T, plot i planted on day p reaches height
// S_i(p, T) = sum_{x=p..T} max(b_i + c_i x, 1) by day T;
// let d_i(T) be the latest planting day still reaching
// a_i (infeasible if even p = 1 fails). Feasibility of
// the deadlines under parent-before-child precedence is
// decided by Lawler's algorithm: schedule days n..1
// backwards, always placing an available node (all
// children placed) with the largest deadline; if the
// largest available deadline is < the day, infeasible.
// Binary search the smallest feasible T.
#include <bits/stdc++.h>
using namespace std;
using i128 = __int128_t;
const long long INF64 = (long long)4e18;
int n;
vector<long long> A, B, C;
vector<int> parent_, childrenCount;
vector<vector<int>> children;

// sum_{x=p..T} max(b + c x, 1), capped above INF64
i128 growthSum(long long b, long long c, long long p, long long T) {
	if (p > T) return 0;
	i128 total = 0;
	if (c == 0) {
		total = (i128)max(b, 1LL) * (T - p + 1);
	} else if (c > 0) {
		// b >= 1, c >= 1 => b + c x >= 1 for all x >= 0
		// arithmetic series of (b + c x)
		i128 cnt = T - p + 1;
		total = cnt * b + (i128)c * (i128)(p + T) * cnt / 2;
	} else {
		// decreasing: b + c x >= 1 iff x <= (b - 1) / (-c)
		long long x1 = (b - 1) / (-c);
		long long hi = min(T, x1);
		if (p <= hi) {
			i128 cnt = hi - p + 1;
			total += cnt * b + (i128)c * (i128)(p + hi) * cnt / 2;
		}
		long long lo2 = max(p, x1 + 1);
		if (lo2 <= T) total += (i128)(T - lo2 + 1); // growth 1 per day
	}
	return total;
}

// latest planting day in [1, n] reaching a_i by day T; -1 if impossible
long long latestDay(int i, long long T) {
	long long need = A[i];
	if (growthSum(B[i], C[i], 1, T) < (i128)need) return -1;
	long long lo = 1, hi = min<long long>(n, T), ans = 1;
	while (lo <= hi) {
		long long mid = (lo + hi) / 2;
		if (growthSum(B[i], C[i], mid, T) >= (i128)need) { ans = mid; lo = mid + 1; }
		else hi = mid - 1;
	}
	return ans;
}

bool feasible(long long T, vector<long long>& d) {
	d.assign(n + 1, -1);
	for (int i = 1; i <= n; i++) {
		d[i] = latestDay(i, T);
		if (d[i] < 0) return false;
	}
	vector<int> rem = childrenCount;
	using pli = pair<long long, int>;
	priority_queue<pli> pq; // max-heap by deadline
	vector<char> avail(n + 1, 0);
	for (int i = 1; i <= n; i++) if (rem[i] == 0) { pq.push({d[i], i}); avail[i] = 1; }
	for (long long day = n; day >= 1; day--) {
		if (pq.empty()) return false;
		auto [dv, v] = pq.top(); pq.pop();
		if (dv < day) return false;
		int p = parent_[v];
		if (p > 0 && --rem[p] == 0) pq.push({d[p], p});
	}
	return true;
}

int main() {
	if (!freopen("tree.in", "r", stdin)) return 0;
	if (!freopen("tree.out", "w", stdout)) return 0;
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!(cin >> n)) return 0;
	A.assign(n + 1, 0); B.assign(n + 1, 0); C.assign(n + 1, 0);
	for (int i = 1; i <= n; i++) cin >> A[i] >> B[i] >> C[i];
	vector<vector<int>> adj(n + 1);
	for (int i = 0; i < n - 1; i++) {
		int u, v; cin >> u >> v;
		adj[u].push_back(v);
		adj[v].push_back(u);
	}
	parent_.assign(n + 1, 0);
	children.assign(n + 1, {});
	childrenCount.assign(n + 1, 0);
	// iterative DFS from root 1
	vector<int> stack = {1};
	parent_[1] = -1;
	vector<int> order;
	while (!stack.empty()) {
		int v = stack.back(); stack.pop_back();
		order.push_back(v);
		for (int to : adj[v]) if (to != parent_[v]) {
			parent_[to] = v;
			children[v].push_back(to);
			stack.push_back(to);
		}
	}
	for (int i = 1; i <= n; i++) childrenCount[i] = (int)children[i].size();
	vector<long long> d;
	long long lo = n - 1, hi = 1000000000LL; // lo infeasible, hi feasible (guaranteed)
	while (hi - lo > 1) {
		long long mid = lo + (hi - lo) / 2;
		if (feasible(mid, d)) hi = mid;
		else lo = mid;
	}
	cout << hi << "\n";
	return 0;
}
