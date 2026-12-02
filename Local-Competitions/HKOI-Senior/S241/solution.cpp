#include <bits/stdc++.h>
using namespace std;

// 2-SAT with CSR implication graphs and iterative Kosaraju.
struct TwoSAT {
	int V;                 // variables
	int L;                 // literals = 2V
	vector<pair<int,int>> clauses; // (p, q) meaning p OR q over literal ids
	TwoSAT(int v = 0) { init(v); }
	void init(int v) { V = v; L = 2 * v; clauses.clear(); }
	static int lit(int var, int val) { return 2 * var + val; } // val: 1=true, 0=false
	static int neg(int l) { return l ^ 1; }
	void addOr(int p, int q) { clauses.emplace_back(p, q); }
	void addUnit(int p) { clauses.emplace_back(p, p); }
	void addImp(int p, int q) { addOr(neg(p), q); } // p -> q

	vector<int> buildCSR(const vector<pair<int,int>>& edges, int n) {
		vector<int> off(n + 1, 0);
		for (auto& e : edges) off[e.first + 1]++;
		for (int i = 0; i < n; i++) off[i + 1] += off[i];
		return off;
	}
	// returns assignment per variable (0/1), or empty if unsatisfiable
	vector<char> solve() {
		int E = (int)clauses.size() * 2;
		vector<pair<int,int>> eg, egr;
		eg.reserve(E); egr.reserve(E);
		for (auto& c : clauses) {
			int p = c.first, q = c.second;
			eg.emplace_back(neg(p), q);  egr.emplace_back(q, neg(p));
			eg.emplace_back(neg(q), p);  egr.emplace_back(p, neg(q));
		}
		auto build = [&](const vector<pair<int,int>>& edges) {
			vector<int> off(L + 1, 0);
			for (auto& e : edges) off[e.first + 1]++;
			for (int i = 0; i < L; i++) off[i + 1] += off[i];
			vector<int> to(edges.size());
			vector<int> cur(off.begin(), off.end() - 1);
			for (auto& e : edges) to[cur[e.first]++] = e.second;
			return pair<vector<int>, vector<int>>(move(off), move(to));
		};
		auto [offG, toG] = build(eg);
		auto [offR, toR] = build(egr);
		// pass 1: finishing order on G (iterative)
		vector<char> used(L, 0);
		vector<int> order;
		order.reserve(L);
		vector<pair<int,int>> st;
		for (int s = 0; s < L; s++) if (!used[s]) {
			st.emplace_back(s, offG[s]);
			used[s] = 1;
			while (!st.empty()) {
				int v = st.back().first;
				int& idx = st.back().second;
				if (idx < offG[v + 1]) {
					int w = toG[idx++];
					if (!used[w]) { used[w] = 1; st.emplace_back(w, offG[w]); }
				} else {
					order.push_back(v);
					st.pop_back();
				}
			}
		}
		// pass 2: components on reversed graph
		vector<int> comp(L, -1);
		int cid = 0;
		vector<int> stack2;
		for (int i = L - 1; i >= 0; i--) {
			int s = order[i];
			if (comp[s] != -1) continue;
			stack2.clear();
			stack2.push_back(s);
			comp[s] = cid;
			while (!stack2.empty()) {
				int v = stack2.back(); stack2.pop_back();
				for (int e = offR[v]; e < offR[v + 1]; e++) {
					int w = toR[e];
					if (comp[w] == -1) { comp[w] = cid; stack2.push_back(w); }
				}
			}
			cid++;
		}
		vector<char> ans(V, 0);
		for (int v = 0; v < V; v++) {
			if (comp[2 * v] == comp[2 * v + 1]) return {};
			ans[v] = comp[2 * v + 1] > comp[2 * v] ? 1 : 0; // Kosaraju: later component = earlier in topo order
		}
		return ans;
	}
};

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, M;
	if (!(cin >> N >> M)) return 0;
	int R = 2 * N + 1, Cc = 2 * M + 1;
	vector<string> g(R);
	for (int i = 0; i < R; i++) cin >> g[i];
	// mirror prefix sums per row and column
	vector<vector<int>> rowPref(R, vector<int>(Cc + 1, 0)), colPref(Cc, vector<int>(R + 1, 0));
	for (int i = 0; i < R; i++)
		for (int j = 0; j < Cc; j++) {
			rowPref[i][j + 1] = rowPref[i][j] + (g[i][j] == 'M');
			colPref[j][i + 1] = colPref[j][i] + (g[i][j] == 'M');
		}
	auto rowMirror = [&](int r, int c1, int c2) { // inclusive range count
		if (c1 > c2) return 0;
		return rowPref[r][c2 + 1] - rowPref[r][c1];
	};
	auto colMirror = [&](int c, int r1, int r2) {
		if (r1 > r2) return 0;
		return colPref[c][r2 + 1] - colPref[c][r1];
	};
	int NM = N * M;
	auto Avar = [&](int i, int j) { return (i - 1) * M + (j - 1); };        // i in 1..N, j in 1..M
	auto Bvar = [&](int j, int i) { return NM + (j - 1) * N + (i - 1); };   // j in 1..M, i in 1..N
	TwoSAT sat(2 * NM);
	// monotonicity: A(i,j) -> A(i,j-1); B(j,i) -> B(j,i-1)
	for (int i = 1; i <= N; i++)
		for (int j = 2; j <= M; j++)
			sat.addImp(TwoSAT::lit(Avar(i, j), 1), TwoSAT::lit(Avar(i, j - 1), 1));
	for (int j = 1; j <= M; j++)
		for (int i = 2; i <= N; i++)
			sat.addImp(TwoSAT::lit(Bvar(j, i), 1), TwoSAT::lit(Bvar(j, i - 1), 1));
	bool impossible = false;
	struct Person { int i, j; char fixed; bool fL, fR, fU, fD; };
	vector<Person> persons;
	for (int i = 1; i <= N && !impossible; i++) {
		for (int j = 1; j <= M; j++) {
			int r = 2 * i - 1, c = 2 * j - 1; // 0-indexed grid position of person (i,j): grid row 2i (1-indexed) -> 2i-1 (0-indexed)
			char ch = g[r][c];
			Person p{i, j, 0, false, false, false, false};
			p.fL = rowMirror(r, 0, c - 1) > 0;
			p.fR = rowMirror(r, c + 1, Cc - 1) > 0;
			p.fU = colMirror(c, 0, r - 1) > 0;
			p.fD = colMirror(c, r + 1, R - 1) > 0;
			int A = Avar(i, j), B = Bvar(j, i);
			if (ch != '?') {
				p.fixed = ch;
				bool forb = (ch == '<' && p.fL) || (ch == '>' && p.fR) || (ch == '^' && p.fU) || (ch == 'v' && p.fD);
				if (forb) { impossible = true; break; }
				if (ch == '<') sat.addUnit(TwoSAT::lit(A, 1));
				else if (ch == '>') sat.addUnit(TwoSAT::lit(A, 0));
				else if (ch == '^') sat.addUnit(TwoSAT::lit(B, 1));
				else if (ch == 'v') sat.addUnit(TwoSAT::lit(B, 0));
			} else {
				// H = forbidden A values (A=1 -> faces L, A=0 -> faces R); V likewise for B (1 -> U, 0 -> D)
				bool h0 = p.fR, h1 = p.fL; // A=0 bad iff fR; A=1 bad iff fL
				bool v0 = p.fD, v1 = p.fU;
				int hCnt = (h0 ? 1 : 0) + (h1 ? 1 : 0);
				int vCnt = (v0 ? 1 : 0) + (v1 ? 1 : 0);
				if (hCnt == 2 && vCnt == 2) { impossible = true; break; }
				if (hCnt == 2) {
					// B must avoid V
					if (v1) sat.addUnit(TwoSAT::lit(B, 0));
					if (v0) sat.addUnit(TwoSAT::lit(B, 1));
				} else if (vCnt == 2) {
					if (h1) sat.addUnit(TwoSAT::lit(A, 0));
					if (h0) sat.addUnit(TwoSAT::lit(A, 1));
				} else if (hCnt == 1 && vCnt == 1) {
					int a = h1 ? 1 : 0; // the bad A value
					int b = v1 ? 1 : 0; // the bad B value
					sat.addOr(TwoSAT::lit(A, 1 - a), TwoSAT::lit(B, 1 - b));
				}
			}
			persons.push_back(p);
		}
	}
	if (impossible) { cout << "Impossible\n"; return 0; }
	vector<char> ans = sat.solve();
	if (ans.empty() && NM > 0) { cout << "Impossible\n"; return 0; }
	if (NM == 0) { cout << "Impossible\n"; return 0; }
	vector<string> out = g;
	for (auto& p : persons) {
		int r = 2 * p.i - 1, c = 2 * p.j - 1;
		if (p.fixed) { out[r][c] = p.fixed; continue; }
		int A = Avar(p.i, p.j), B = Bvar(p.j, p.i);
		char d;
		if (ans[A]) { // horizontal candidate: L
			if (!p.fL) d = '<';
			else d = ans[B] ? '^' : 'v';
		} else {      // horizontal candidate: R
			if (!p.fR) d = '>';
			else d = ans[B] ? '^' : 'v';
		}
		out[r][c] = d;
	}
	cout << "Possible\n";
	for (auto& row : out) cout << row << '\n';
	return 0;
}
