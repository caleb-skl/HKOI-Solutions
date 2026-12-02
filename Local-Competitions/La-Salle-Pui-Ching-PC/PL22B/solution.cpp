// PL22B - Balanced Splitting
// For a query [L, R] let Z, O be the numbers of zeros and ones.
// A sub-array with exactly Z/2 zeros and O/2 ones exists iff Z
// and O are both even (the zero-count of a sliding window of
// length h = (R-L+1)/2 changes by at most 1 per step, starts
// and ends symmetric around Z/2). Any window of length h with
// exactly Z/2 zeros automatically has O/2 ones.
//
// Such a window is found as follows. Let d = (zeros in the
// first half) - Z/2. If d = 0 the first half works. If d < 0,
// mirror the interval (d becomes positive). For d > 0 anchor
// windows at zero positions: G(j) = number of zeros in the
// length-h window starting just after the j-th zero of the
// first half. G(0) = Z/2 + d, G(Z1) = Z/2 - d, and G drops by
// at most 1 per step, so scanning j from Z1 downwards with
// jumps of size (target - G(j)) cannot overshoot the target
// and must land on a j with G(j) = Z/2.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, Q;
	if (!(cin >> N >> Q)) return 0;
	string S;
	cin >> S;
	S = " " + S; // 1-indexed
	vector<int> P0(N + 1, 0);
	vector<int> ZP; // positions of zeros, ZP[k-1] = position of k-th zero
	for (int i = 1; i <= N; i++) {
		P0[i] = P0[i - 1] + (S[i] == '0');
		if (S[i] == '0') ZP.push_back(i);
	}
	auto cnt0 = [&](int l, int r) { return P0[r] - P0[l - 1]; };
	while (Q--) {
		int L, R;
		cin >> L >> R;
		int len = R - L + 1;
		int Z = cnt0(L, R), O = len - Z;
		if ((Z & 1) || (O & 1)) {
			cout << -1 << '\n';
			continue;
		}
		int tau = Z / 2, h = len / 2;
		int A = P0[L - 1]; // zeros before L
		int Z1 = cnt0(L, L + h - 1);
		int d = Z1 - tau;
		int ansA; // window start in the working orientation
		if (d == 0) {
			ansA = L;
			cout << ansA << ' ' << ansA + h - 1 << '\n';
			continue;
		}
		// Orientation: mirror = false keeps [L, R]; mirror = true
		// works on the reversed interval, where the first half is
		// the original second half. In mirrored coordinates the
		// k-th zero (1-indexed from the mirrored left) is at
		// position (L + R) - ZP[A + Z - k].
		bool mirror = d < 0;
		// zero position of the j-th zero of the working first half,
		// j = 0..Z1w, in working coordinates; j = 0 is the sentinel L-1.
		int Z1w = mirror ? (Z - Z1) : Z1;
		auto zpos = [&](int j) -> int {
			if (j == 0) return L - 1;
			if (!mirror) return ZP[A + j - 1];
			return (L + R) - ZP[A + Z - j];
		};
		// count of zeros (working orientation) at positions <= x
		// in working coordinates.
		auto cnt0w = [&](int x) -> int {
			if (!mirror) return P0[x];
			// working position x <-> original position L + R - x;
			// zeros with working position <= x are original zeros
			// at positions >= L + R - x.
			int orig = L + R - x;
			return A + (Z - (P0[orig - 1] - A));
		};
		// G(j) = zeros in the working window (zpos(j), zpos(j)+h]
		auto G = [&](int j) -> int {
			int z = zpos(j);
			return cnt0w(z + h) - (A + j);
		};
		int j = Z1w;
		int found = -1;
		for (int jumps = 0; jumps < 1000; jumps++) {
			int Gj = G(j);
			if (Gj == tau) { found = j; break; }
			int e = tau - Gj; // > 0 by the no-overshoot invariant
			if (e <= 0) { found = -2; break; } // should not happen
			j -= e;
			if (j <= 0) {
				// crossing is in [0, old j]: scan down
				for (int jj = j + e; jj >= 0; jj--)
					if (G(jj) == tau) { found = jj; break; }
				break;
			}
		}
		if (found == -1) { // fallback: linear scan over j
			for (int jj = Z1w; jj >= 0; jj--)
				if (G(jj) == tau) { found = jj; break; }
		}
		int aWork = zpos(found) + 1; // window start, working coords
		int aOrig = mirror ? (L + R - (aWork + h - 1)) : aWork;
		cout << aOrig << ' ' << aOrig + h - 1 << '\n';
	}
	return 0;
}
