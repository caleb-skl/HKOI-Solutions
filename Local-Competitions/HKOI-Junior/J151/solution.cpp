// J151 Inverse Problem: output N distinct int32 values summing
// to M. Take two extreme values x + y = M (y = 2^31 - 1 for
// M >= 0, y = -2^31 for M < 0; shift by 1 if x would be 0) and
// fill the other N - 2 slots with a zero-sum set of distinct
// small values: pairs (j, -j), plus a zero-sum triple
// (t, t + 1, -(2t + 1)) when an odd count is needed, or {0} when
// exactly one filler is needed -- all chosen to avoid x and y.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long N, M;
	if (!(cin >> N >> M)) return 0;
	const long long HI = 2147483647LL, LO = -2147483648LL;
	if (N == 1) {
		cout << M << "\n";
		return 0;
	}
	long long x, y;
	if (M >= 0) { y = HI; x = M - y; if (x == 0) { y = HI - 1; x = 1; } }
	else { y = LO; x = M - y; if (x == 0) { y = LO + 1; x = -1; } }
	vector<long long> filler;
	long long F = N - 2;
	if (F == 1) {
		filler.push_back(0); // x != 0 by the adjustment above
	} else {
		if (F % 2 == 1) {
			for (long long t : {400000LL, 500001LL, 600002LL, 700003LL}) {
				if (t != x && t + 1 != x && -(2 * t + 1) != x) {
					filler.push_back(t);
					filler.push_back(t + 1);
					filler.push_back(-(2 * t + 1));
					break;
				}
			}
			F -= 3;
		}
		for (long long j = 1; F >= 2; j++) {
			if (x != 0 && j == llabs(x)) continue;
			filler.push_back(j);
			filler.push_back(-j);
			F -= 2;
		}
	}
	bool first = true;
	auto emit = [&](long long v) {
		if (!first) cout << ' ';
		first = false;
		cout << v;
	};
	for (long long v : filler) emit(v);
	emit(x);
	emit(y);
	cout << "\n";
	return 0;
}
