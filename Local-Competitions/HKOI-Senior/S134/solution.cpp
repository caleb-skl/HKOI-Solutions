// S134 Unfair Santa Claus
// Candies 1..N are handed out in our chosen order; each goes to the
// child with the smaller total (ties to Alice). With d = Alice - Bob,
// a candy goes to Alice iff d <= 0. The maximum possible final d is N
// when N = 0 or 1 (mod 4) and N-1 otherwise (d <= N since Alice can
// only receive at d <= 0; d = N needs an equal split of the rest,
// possible iff N(N-1)/4 is an integer; d and the total have the same
// parity). Constructions (block (a, a+1, a+3, a+2) returns d to 0):
//   N = 1 (mod 4): blocks over 1..N-1, then N.
//   N = 3 (mod 4): blocks over 1..N-3, then N-2, N-1, then N.
//   N = 0 (mod 4): 1,2,3 (d=2), pairs (2k+1, 2k) - their end states
//     cycle 1,0,1,0,... and the last pair index N/2-1 is odd, ending
//     at 0 - then N.
//   N = 2 (mod 4): 1,3,2 (d=0), blocks over 4..N-3, then N-2, N-1, N.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long N;
	if (!(cin >> N)) return 0;
	long long a;
	for (long long i = 0; i < N; i++) cin >> a; // permutation of 1..N; the set is what matters
	vector<long long> out;
	out.reserve(max(0LL, N));
	auto block = [&](long long b) { // (b, b+1, b+3, b+2), zero-return
		out.push_back(b); out.push_back(b + 1); out.push_back(b + 3); out.push_back(b + 2);
	};
	if (N == 1) out = {1};
	else if (N == 2) out = {2, 1};
	else if (N == 3) out = {1, 2, 3};
	else if (N == 4) out = {1, 3, 2, 4};
	else if (N % 4 == 1) {
		for (long long b = 1; b + 3 <= N - 1; b += 4) block(b);
		out.push_back(N);
	} else if (N % 4 == 3) {
		for (long long b = 1; b + 3 <= N - 3; b += 4) block(b);
		out.push_back(N - 2); out.push_back(N - 1); out.push_back(N);
	} else if (N % 4 == 0) {
		out = {1, 2, 3};
		for (long long k = 2; k <= N / 2 - 1; k++) { out.push_back(2 * k + 1); out.push_back(2 * k); }
		out.push_back(N);
	} else { // N % 4 == 2, N >= 6
		out = {1, 3, 2};
		for (long long b = 4; b + 3 <= N - 3; b += 4) block(b);
		out.push_back(N - 2); out.push_back(N - 1); out.push_back(N);
	}
	for (long long i = 0; i < (long long)out.size(); i++) {
		if (i) cout << ' ';
		cout << out[i];
	}
	cout << "\n";
	return 0;
}
