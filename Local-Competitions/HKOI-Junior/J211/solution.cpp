// J211 Paint Shop: minimum cost to obtain at least N litres of a
// target colour. Red, green and blue are each mixable from two
// primaries (M+Y -> 2R, C+Y -> 2G, C+M -> 2B); the cheapest way to
// get at least v litres of such a colour costs
//   (v div 2) * min(mix, 2 * price) + (v mod 2) * min(price, mix)
// (fill with mixes or direct pairs, plus at most one odd litre).
// Black's five mixing routes consume red/green/blue only through
// those "at least" functions applied to (t_c + 2 t_route), whose
// parity depends only on t_c, the number of R+G+B batches. Hence,
// with u_X = min(mix_X, 2 price_X) and w_X = min(price_X, mix_X):
// each C+2R batch costs pC + u_R, each M+2G batch pM + u_G, each
// Y+2B batch pY + u_B, each C+M+Y batch pC + pM + pY, and t batches
// of R+G+B cost (t div 2)(u_R + u_G + u_B) + (t mod 2)(w_R + w_G +
// w_B). All batches yield 3 litres; leftover demand is bought
// directly. The optimum over the total batch count T and the
// R+G+B count t_c is found by trying, for each T, the extreme t_c
// values of each parity (the cost is linear in t_c within a parity).
#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	i64 pC, pM, pY, pK, pR, pG, pB;
	if (!(cin >> pC >> pM >> pY >> pK >> pR >> pG >> pB)) return 0;
	i64 N;
	string S;
	cin >> N >> S;
	i64 mixR = pM + pY, mixG = pC + pY, mixB = pC + pM;
	auto atleast = [&](i64 v, i64 price, i64 mix) {
		return (v / 2) * min(mix, 2 * price) + (v % 2) * min(price, mix);
	};
	i64 ans;
	if (S == "cyan") ans = N * pC;
	else if (S == "magenta") ans = N * pM;
	else if (S == "yellow") ans = N * pY;
	else if (S == "red") ans = atleast(N, pR, mixR);
	else if (S == "green") ans = atleast(N, pG, mixG);
	else if (S == "blue") ans = atleast(N, pB, mixB);
	else { // black
		i64 uR = min(mixR, 2 * pR), uG = min(mixG, 2 * pG), uB = min(mixB, 2 * pB);
		i64 wR = min(pR, mixR), wG = min(pG, mixG), wB = min(pB, mixB);
		i64 U = uR + uG + uB, W = wR + wG + wB;
		i64 clin = min(min(pC + pM + pY, pC + uR), min(pM + uG, pY + uB));
		ans = N * pK; // T = 0
		i64 Tmax = (N + 2) / 3;
		for (i64 T = 1; T <= Tmax; T++) {
			i64 deficit = max(0LL, N - 3 * T);
			i64 tcs[4] = {0, 1, T - 1, T};
			for (i64 tc : tcs) {
				if (tc < 0 || tc > T) continue;
				i64 cost = (tc / 2) * U + (tc % 2) * W + (T - tc) * clin + deficit * pK;
				ans = min(ans, cost);
			}
		}
	}
	cout << ans << "\n";
	return 0;
}
