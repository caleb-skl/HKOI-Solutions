// PL18K Kids' Entertainment
// Seven-segment digits: segment counts, and the
// (upper, lower) on/off patterns of the left pair
// (f, e) and right pair (b, c) of segments. If X != 1
// and right(X) == left(Y), the shared part is merged
// and its lit segments are counted once.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	// segments: a,b,c,d,e,f,g
	const int SEG[10] = {6, 2, 5, 5, 4, 5, 6, 3, 7, 6};
	// left part (f, e), right part (b, c) as bitmasks (upper bit, lower bit)
	const int LEFT[10]  = {3, 0, 1, 0, 2, 2, 3, 0, 3, 2};
	const int RIGHT[10] = {3, 3, 2, 3, 3, 1, 1, 3, 3, 3};
	int T;
	if (!(cin >> T)) return 0;
	while (T--) {
		int v; cin >> v;
		int X = v / 10, Y = v % 10;
		int total = SEG[X] + SEG[Y];
		if (X != 1 && RIGHT[X] == LEFT[Y]) total -= __builtin_popcount(RIGHT[X]);
		cout << total << "\n";
	}
	return 0;
}
