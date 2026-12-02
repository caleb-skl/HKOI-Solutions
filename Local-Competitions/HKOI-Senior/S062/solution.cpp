// S062 Toggle
// Toggling rows R and columns C (each at most once - twice cancels)
// leaves cell (i, j) = board[i][j] XOR R_i XOR C_j. The score
// depends on the number of white cells after the operations, so we
// maximise white cells over all parity patterns: enumerate the
// column pattern C (fixing C_0 = 0, since C and its complement give
// the same white count) and choose each row's parity greedily -
// a row contributes max(pc, A - pc) whites where pc is the
// popcount of (row XOR C). The board is transposed first if that
// makes the enumerated dimension smaller. Among the best pattern
// and its complement, the one with fewer operations is output;
// for an exactly solvable board this is the minimum-operation
// all-white solution.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	// First line: "A B", or a lone integer (sample) meaning A = B.
	string line;
	if (!getline(cin, line)) return 0;
	istringstream iss(line);
	int A, B;
	iss >> A;
	if (!(iss >> B)) B = A;
	vector<string> board(B);
	for (int i = 0; i < B; i++) {
		if (!getline(cin, board[i])) board[i] = "";
		while ((int)board[i].size() < A && cin) { string extra; getline(cin, extra); board[i] += extra; }
	}
	bool transposed = false;
	if (A > B) {
		// transpose so the enumerated dimension (columns) is min(A, B)
		vector<string> nb(A, string(B, '0'));
		for (int i = 0; i < B; i++)
			for (int j = 0; j < A; j++) nb[j][i] = board[i][j];
		board = nb;
		swap(A, B);
		transposed = true;
	}
	// row masks over A bits
	vector<unsigned int> rows(B);
	for (int i = 0; i < B; i++) {
		unsigned int m = 0;
		for (int j = 0; j < A; j++) if (board[i][j] == '1') m |= 1u << j;
		rows[i] = m;
	}
	// group identical rows
	sort(rows.begin(), rows.end());
	vector<pair<unsigned int, int>> groups;
	for (unsigned int m : rows) {
		if (!groups.empty() && groups.back().first == m) groups.back().second++;
		else groups.push_back({m, 1});
	}
	int bestWhite = -1;
	unsigned int bestC = 0;
	unsigned int totalMasks = 1u << (A - 1); // C_0 fixed to 0 (complement symmetry)
	for (unsigned int half = 0; half < totalMasks; half++) {
		unsigned int C = half << 1; // bit 0 = 0
		int white = 0;
		for (auto &[m, mult] : groups) {
			int pc = __builtin_popcount(m ^ C);
			white += mult * max(pc, A - pc);
		}
		if (white > bestWhite) { bestWhite = white; bestC = C; }
	}
	// reconstruct row parities for bestC
	vector<int> R(B);
	{
		int idx = 0;
		// rows were sorted; recompute per original row instead:
	}
	vector<unsigned int> origRows(B);
	for (int i = 0; i < B; i++) {
		unsigned int m = 0;
		for (int j = 0; j < A; j++) if (board[i][j] == '1') m |= 1u << j;
		origRows[i] = m;
		int pc = __builtin_popcount(m ^ bestC);
		R[i] = (pc > A - pc) ? 1 : 0; // R_i = 1 gives pc whites, R_i = 0 gives A - pc
	}
	int ops = 0;
	for (int r : R) ops += r;
	ops += __builtin_popcount(bestC);
	int opsComp = (A + B) - ops;
	vector<string> outOps;
	auto build = [&](bool complement) {
		outOps.clear();
		for (int j = 0; j < A; j++) {
			int c = (bestC >> j) & 1;
			if (complement) c ^= 1;
			if (c) {
				if (transposed) outOps.push_back(to_string(j + 1)); // transposed columns = original rows
				else outOps.push_back(string(1, char('A' + j)));
			}
		}
		for (int i = 0; i < B; i++) {
			int r = R[i];
			if (complement) r ^= 1;
			if (r) {
				if (transposed) outOps.push_back(string(1, char('A' + i))); // transposed rows = original columns
				else outOps.push_back(to_string(i + 1));
			}
		}
	};
	build(opsComp < ops);
	cout << outOps.size() << "\n";
	for (auto &s : outOps) cout << s << "\n";
	return 0;
}
