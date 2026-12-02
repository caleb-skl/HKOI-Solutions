// S141 Dividing the Cities
// Two-mode communication: Mode A gets a graph and a valid 10-colouring
// and outputs a 01 hint; Mode B gets the same graph and the hint and
// outputs a valid colouring. Both modes build the SAME spanning forest
// from the graph alone (Kruskal over the edges in input order, then
// BFS from each tree's smallest vertex, neighbours ascending). The
// hint is a mixed-radix number: for each tree root its colour
// (base 10), and for every other vertex the difference to its parent's
// colour modulo 10, which lies in 1..9 for a proper colouring
// (base 9). Mode B decodes the digits from the least significant end
// and propagates colours down the forest. Length is about
// 3.17*(N - components) + 3.32*components bits: within the 4800-bit
// full-score bound for the N <= 100 variant, and roughly 9500 bits
// (partial score, about 45 points by the stated formula) at N = 3000.
#include <bits/stdc++.h>
using namespace std;

struct Big {
	vector<uint32_t> d; // little-endian
	void mulAdd(uint32_t m, uint32_t a) {
		uint64_t carry = a;
		for (size_t i = 0; i < d.size(); i++) {
			uint64_t cur = (uint64_t)d[i] * m + carry;
			d[i] = (uint32_t)cur;
			carry = cur >> 32;
		}
		while (carry) { d.push_back((uint32_t)carry); carry >>= 32; }
	}
	uint32_t divmod(uint32_t m) {
		uint64_t rem = 0;
		for (int i = (int)d.size() - 1; i >= 0; i--) {
			uint64_t cur = (rem << 32) | d[i];
			d[i] = (uint32_t)(cur / m);
			rem = cur % m;
		}
		while (!d.empty() && d.back() == 0) d.pop_back();
		return (uint32_t)rem;
	}
	bool isZero() const { return d.empty(); }
};

struct DSU {
	vector<int> p;
	DSU(int n = 0) : p(n) { iota(p.begin(), p.end(), 0); }
	int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
	bool unite(int a, int b) {
		a = find(a); b = find(b);
		if (a == b) return false;
		p[a] = b;
		return true;
	}
};

struct Slot { int v, parent, radix; };

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	char mode;
	if (!(cin >> mode)) return 0;
	int N, M;
	cin >> N >> M;
	vector<pair<int,int>> edges;
	edges.reserve(M);
	vector<vector<int>> adj(N + 1);
	DSU dsu(N + 1);
	for (int i = 0; i < M; i++) {
		int x, y; cin >> x >> y;
		edges.emplace_back(x, y);
		if (dsu.unite(x, y)) {
			adj[x].push_back(y);
			adj[y].push_back(x);
		}
	}
	for (int v = 1; v <= N; v++) sort(adj[v].begin(), adj[v].end());
	// deterministic BFS slots
	vector<Slot> slots;
	vector<int> parent(N + 1, -1);
	for (int s = 1; s <= N; s++) if (parent[s] == -1) {
		parent[s] = 0;
		slots.push_back({s, 0, 10});
		queue<int> q; q.push(s);
		while (!q.empty()) {
			int u = q.front(); q.pop();
			for (int w : adj[u]) if (parent[w] == -1) {
				parent[w] = u;
				slots.push_back({w, u, 9});
				q.push(w);
			}
		}
	}
	if (mode == 'A') {
		vector<int> col(N + 1);
		for (int i = 1; i <= N; i++) cin >> col[i];
		Big val;
		for (auto &sl : slots) {
			uint32_t sym;
			if (sl.parent == 0) sym = (uint32_t)(col[sl.v] - 1);
			else {
				int diff = ((col[sl.v] - col[sl.parent]) % 10 + 10) % 10;
				sym = (uint32_t)(diff - 1);
			}
			val.mulAdd((uint32_t)sl.radix, sym);
		}
		if (val.isZero()) { cout << "0\n"; return 0; }
		string bits;
		while (!val.isZero()) bits.push_back(char('0' + val.divmod(2)));
		reverse(bits.begin(), bits.end());
		cout << bits << "\n";
	} else {
		int L; string S;
		cin >> L >> S;
		Big val;
		for (char ch : S) val.mulAdd(2, (uint32_t)(ch - '0'));
		vector<int> sym(slots.size());
		for (int i = (int)slots.size() - 1; i >= 0; i--)
			sym[i] = (int)val.divmod((uint32_t)slots[i].radix);
		vector<int> col(N + 1);
		for (size_t i = 0; i < slots.size(); i++) {
			auto &sl = slots[i];
			if (sl.parent == 0) col[sl.v] = sym[i] + 1;
			else col[sl.v] = (col[sl.parent] - 1 + (sym[i] + 1)) % 10 + 1;
		}
		for (int i = 1; i <= N; i++) {
			if (i > 1) cout << ' ';
			cout << col[i];
		}
		cout << "\n";
	}
	return 0;
}
