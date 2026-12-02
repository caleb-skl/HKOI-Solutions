// G272 Uno Overload
// Turns cycle Alice -> Bob -> Charlie from the named starter.
// Every player plays a +2 while they still have one; the first
// player whose turn arrives with none left draws the counter.
// If player i's turns are at offsets o_i (mod 3) from the start
// and they hold c_i cards, they fail at turn o_i + 3 c_i; the
// game ends at the smallest such turn t*, and the counter is
// 2 t* (every earlier turn added 2).
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	string X;
	if (!(cin >> X)) return 0;
	long long c[3];
	cin >> c[0] >> c[1] >> c[2]; // Alice, Bob, Charlie
	const char *names[3] = {"Alice", "Bob", "Charlie"};
	int start = X == "Alice" ? 0 : X == "Bob" ? 1 : 2;
	long long bestT = LLONG_MAX;
	int bestP = -1;
	for (int k = 0; k < 3; k++) {
		int p = (start + k) % 3; // player whose turns are at offset k
		long long t = k + 3 * c[p];
		if (t < bestT) { bestT = t; bestP = p; }
	}
	cout << names[bestP] << "\n" << 2 * bestT << "\n";
	return 0;
}
