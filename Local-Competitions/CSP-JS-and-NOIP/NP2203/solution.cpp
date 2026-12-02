// NP2203 - Logical Expression
// Parse the expression into an AST with an iterative
// shunting-yard parser (& binds tighter than |, both
// left-associative), then evaluate with an explicit task
// stack so nesting depth up to |s| = 10^6 cannot overflow
// the call stack. Evaluation is C++-style short-circuit:
// for a&b, if the left value is 0 the right subtree is
// never evaluated and one &-short-circuit is counted;
// for a|b, if the left value is 1 the right subtree is
// skipped and one |-short-circuit is counted. Skipped
// subtrees contribute nothing.
#include <bits/stdc++.h>
using namespace std;

struct Node {
	int type; // 0 = value, 1 = AND, 2 = OR
	int val;
	int l, r;
};

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!freopen("expr.in", "r", stdin)) return 0;
	freopen("expr.out", "w", stdout);
	string s, line;
	while (getline(cin, line)) {
		for (char ch : line) if (ch != ' ' && ch != '\t' && ch != '\r') s.push_back(ch);
	}
	if (s.empty()) return 0;
	vector<Node> nodes;
	nodes.reserve(s.size());
	vector<int> nst;   // node stack
	vector<char> ost;  // operator stack: '&', '|', '('
	auto prec = [](char op) { return op == '&' ? 2 : 1; };
	auto reduce = [&]() {
		char op = ost.back(); ost.pop_back();
		int r = nst.back(); nst.pop_back();
		int l = nst.back(); nst.pop_back();
		nodes.push_back({op == '&' ? 1 : 2, 0, l, r});
		nst.push_back((int)nodes.size() - 1);
	};
	for (char ch : s) {
		if (ch == '0' || ch == '1') {
			nodes.push_back({0, ch - '0', -1, -1});
			nst.push_back((int)nodes.size() - 1);
		} else if (ch == '(') {
			ost.push_back('(');
		} else if (ch == ')') {
			while (ost.back() != '(') reduce();
			ost.pop_back();
		} else { // '&' or '|'
			while (!ost.empty() && ost.back() != '(' && prec(ost.back()) >= prec(ch)) reduce();
			ost.push_back(ch);
		}
	}
	while (!ost.empty()) reduce();
	int root = nst.back();

	// Iterative evaluation.
	// Task kinds: 0 = evaluate node, 1 = AND right-decision,
	// 2 = OR right-decision.
	struct Task { int node; int kind; };
	vector<Task> tasks;
	vector<int> vals;
	tasks.push_back({root, 0});
	long long cntAnd = 0, cntOr = 0;
	while (!tasks.empty()) {
		Task t = tasks.back(); tasks.pop_back();
		if (t.kind == 0) {
			const Node& nd = nodes[t.node];
			if (nd.type == 0) {
				vals.push_back(nd.val);
			} else {
				tasks.push_back({t.node, nd.type == 1 ? 1 : 2});
				tasks.push_back({nd.l, 0});
			}
		} else if (t.kind == 1) { // AND: left value on top
			int lv = vals.back(); vals.pop_back();
			if (lv == 0) {
				cntAnd++;
				vals.push_back(0);
			} else {
				tasks.push_back({nodes[t.node].r, 0});
			}
		} else { // OR: left value on top
			int lv = vals.back(); vals.pop_back();
			if (lv == 1) {
				cntOr++;
				vals.push_back(1);
			} else {
				tasks.push_back({nodes[t.node].r, 0});
			}
		}
	}
	cout << vals.back() << "\n" << cntAnd << ' ' << cntOr << "\n";
	return 0;
}
