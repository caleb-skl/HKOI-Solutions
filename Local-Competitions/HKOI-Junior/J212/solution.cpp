// J212 Paint the Floor: in the triangular array (row x has tiles
// (x, 1..x)), a Red action with line L paints the diagonal
// x - y = L - 1, a Green action paints the column y = L, and a Blue
// action paints the row x = N - L + 1 (line definitions as shown in
// the statement's figures). A tile (x, y) lies on exactly one line
// of each family -- red line x - y + 1, green line y, blue line
// N - x + 1 -- so its final colour is the colour of the latest
// action among the last actions on those three lines, or W if none.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, P;
	if (!(cin >> N >> P)) return 0;
	vector<int> lastR(N + 2, 0), lastG(N + 2, 0), lastB(N + 2, 0);
	for (int i = 1; i <= P; i++) {
		char C;
		int L;
		cin >> C >> L;
		if (C == 'R') lastR[L] = i;
		else if (C == 'G') lastG[L] = i;
		else lastB[L] = i;
	}
	int Q;
	cin >> Q;
	while (Q--) {
		int x, y;
		cin >> x >> y;
		int best = 0;
		char ans = 'W';
		if (lastR[x - y + 1] > best) { best = lastR[x - y + 1]; ans = 'R'; }
		if (lastG[y] > best) { best = lastG[y]; ans = 'G'; }
		if (lastB[N - x + 1] > best) { best = lastB[N - x + 1]; ans = 'B'; }
		cout << ans << "\n";
	}
	return 0;
}
