// S192 Two Towers
// Cell value = max(PA - distA, PB - distB) with Manhattan distances.
// N * M <= 100000, so evaluate every cell directly.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long N, M, PA, PB;
	if (!(cin >> N >> M >> PA >> PB)) return 0;
	long long xA, yA, xB, yB;
	cin >> xA >> yA >> xB >> yB;
	long long ans = LLONG_MAX;
	for (long long i = 1; i <= N; i++) {
		for (long long j = 1; j <= M; j++) {
			long long da = llabs(xA - i) + llabs(yA - j);
			long long db = llabs(xB - i) + llabs(yB - j);
			ans = min(ans, max(PA - da, PB - db));
		}
	}
	cout << ans << "\n";
	return 0;
}
