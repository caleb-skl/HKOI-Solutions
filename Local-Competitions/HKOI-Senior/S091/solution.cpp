// S091 Colored Balls
// Label the colours R=0, G=1, B=2. When two balls x, y are thrown,
// the opponent gains colour -(x+y) mod 3 in both cases (x == y gives
// -2x = x; x != y gives the third colour). Track the colour sums
// S_P, S_C of the two hands (mod 3); drawn reds add 0. Every move
// subtracts its thrown pair-sum from both sums, so with T the total
// of all thrown pair-sums, S_P(final) = S_P(0) - T and
// S_C(final) = S_C(0) - T. The totals evolve independently of the
// choices and always reach the end state (Peter 1 ball, Chris 0),
// where S_C(final) = 0 forces T = S_C(0). Hence Peter's last ball
// has colour (S_P(0) - S_C(0)) mod 3 - the game always terminates
// and the colour is never uncertain. (Verified against exhaustive
// game-tree search on small states.)
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long R1, G1, B1, R2, G2, B2;
	if (!(cin >> R1 >> G1 >> B1 >> R2 >> G2 >> B2)) return 0;
	long long sp = (G1 + 2 * (B1 % 3)) % 3;
	long long sc = (G2 + 2 * (B2 % 3)) % 3;
	long long ans = ((sp - sc) % 3 + 3) % 3;
	cout << "RGB"[ans] << "\n";
	return 0;
}
