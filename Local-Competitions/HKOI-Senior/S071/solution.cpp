// S071 Storage Centre
// Minimise the maximum Manhattan distance to the ruins over integer
// (x, y) in [1, N] x [1, M]. With u = x + y and v = x - y, Manhattan
// distance equals max(|du|, |dv|), so this is an L-infinity
// 1-centre problem in (u, v), with u = v (mod 2) and (u, v) ranging
// over the rectangle [2, N+M] x [1-M, N-1]. The optimal radius is
// R = max(ceil((maxU-minU)/2), ceil((maxV-minV)/2)), possibly +1
// when parity or the box blocks every centre at radius R; try
// R, R+1, R+2 and take the first feasible (u, v).
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	ll N, M;
	if (!(cin >> N >> M)) return 0;
	int K;
	cin >> K;
	ll minU = LLONG_MAX, maxU = LLONG_MIN, minV = LLONG_MAX, maxV = LLONG_MIN;
	for (int i = 0; i < K; i++) {
		ll X, Y;
		cin >> X >> Y;
		ll u = X + Y, v = X - Y;
		minU = min(minU, u); maxU = max(maxU, u);
		minV = min(minV, v); maxV = max(maxV, v);
	}
	ll R0 = max((maxU - minU + 1) / 2, (maxV - minV + 1) / 2);
	for (ll R = R0; R <= R0 + 2; R++) {
		ll uLo = max(2LL, maxU - R), uHi = min(N + M, minU + R);
		ll vLo = max(1 - M, maxV - R), vHi = min(N - 1, minV + R);
		if (uLo > uHi || vLo > vHi) continue;
		// find u in [uLo, uHi], v in [vLo, vHi] with u = v (mod 2)
		for (ll u = uLo; u <= min(uHi, uLo + 1); u++) {
			ll v = vLo;
			if ( ((v - u) & 1LL) != 0 && v + 1 <= vHi) v++;
			if (((v - u) & 1LL) != 0) continue;
			ll x = (u + v) / 2, y = (u - v) / 2;
			if (1 <= x && x <= N && 1 <= y && y <= M) {
				cout << x << ' ' << y << "\n";
				return 0;
			}
		}
	}
	return 0; // unreachable: a feasible centre always exists
}
