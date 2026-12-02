// G276 I Am Going Down!
// Morale after day i is max(0, (#plus - #minus) among the first i
// characters) - the literal reading of the statement, pinned by
// Sample 2 (7 6 3 is Impossible: a final morale v > 0 in N steps
// needs v = 2p - N, so v and N have the same parity; the
// reflected-walk reading would allow 6 in 7 steps and is thereby
// refuted). Hence a target v is reachable iff v = 0 or
// v = N (mod 2) (with 0 <= v <= N). Dominance at day N forces
// A >= B. Construction when A >= B and both targets are
// reachable: Alice takes all her pluses first, then minuses
// (her morale is never clamped and ends at A); Bob takes all
// minuses first, then pluses (his morale is 0 until late, then
// climbs to B); a zero target is all minuses. The pointwise
// inequality a_i >= b_i is checked in the README analysis.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long N, A, B;
	if (!(cin >> N >> A >> B)) return 0;
	auto reachable = [&](long long v) {
		return v == 0 || ((N - v) % 2 == 0);
	};
	if (A < B || !reachable(A) || !reachable(B)) {
		cout << "Impossible\n";
		return 0;
	}
	string SA, SB;
	if (A == 0) SA = string(N, '-');
	else {
		long long p = (N + A) / 2;
		SA = string(p, '+') + string(N - p, '-');
	}
	if (B == 0) SB = string(N, '-');
	else {
		long long p = (N + B) / 2;
		SB = string(N - p, '-') + string(p, '+');
	}
	cout << "Possible\n" << SA << "\n" << SB << "\n";
	return 0;
}
