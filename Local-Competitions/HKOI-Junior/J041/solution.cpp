// J041 Traffic Lights: all lights switch from green to red
// simultaneously now; light i repeats that switch every
// R_i + G_i seconds. The next simultaneous switch is at the
// least common multiple of all cycle lengths (guaranteed to
// fit in 2^31; computed in 64-bit with divide-before-multiply).
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	ll ans = 1;
	for (int i = 0; i < N; i++) {
		ll R, G;
		cin >> R >> G;
		ll cyc = R + G;
		ans = ans / std::gcd(ans, cyc) * cyc;
	}
	cout << ans << "\n";
	return 0;
}
