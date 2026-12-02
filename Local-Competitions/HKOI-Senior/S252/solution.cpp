// S252 Digit Puzzle
// With standard precedence the left side is a signed sum of block products
// (blocks = maximal *-runs). Setting every digit to 1 makes every block 1,
// giving the sum D0 = (#plus blocks) - (#minus blocks). Changing one block's
// product from 1 to v (1 <= v <= 9, by setting one digit to v and the rest
// to 1) shifts the sum by +(v-1) for a plus block or -(v-1) for a minus
// block, so the reachable sums form the whole interval [D0 - 8m, D0 + 8p]
// (p, m = numbers of plus/minus blocks). Feasible iff this interval meets
// [1, 9]; the construction distributes the needed shift greedily.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	string S;
	cin >> S;
	// blocks over digits d_1..d_N: block b has sign sign[b] and digit range
	vector<int> sign;      // +1 / -1 per block
	vector<int> firstDig;  // first digit index (0-based) of the block
	sign.push_back(+1);
	firstDig.push_back(0);
	for (int i = 0; i < N - 1; i++) {
		if (S[i] == '+') { sign.push_back(+1); firstDig.push_back(i + 1); }
		else if (S[i] == '-') { sign.push_back(-1); firstDig.push_back(i + 1); }
	}
	int B = sign.size();
	long long p = 0, m = 0;
	for (int s : sign) (s > 0 ? p : m)++;
	long long D0 = p - m;
	long long lo = D0 - 8 * m, hi = D0 + 8 * p;
	if (lo > 9 || hi < 1) {
		cout << "Impossible\n";
		return 0;
	}
	long long target = max(1LL, min(9LL, D0));
	if (target < lo) target = lo;
	if (target > hi) target = hi;
	long long delta = target - D0; // distribute over blocks of matching sign
	vector<int> dig(N + 1, 1);     // d_1..d_N, d_{N+1}
	for (int b = 0; b < B && delta != 0; b++) {
		if (delta > 0 && sign[b] > 0) {
			long long take = min(8LL, delta);
			dig[firstDig[b]] = int(1 + take);
			delta -= take;
		} else if (delta < 0 && sign[b] < 0) {
			long long take = min(8LL, -delta);
			dig[firstDig[b]] = int(1 + take);
			delta += take;
		}
	}
	dig[N] = int(target);
	cout << "Possible\n";
	for (int i = 0; i <= N; i++) {
		if (i) cout << ' ';
		cout << dig[i];
	}
	cout << "\n";
	return 0;
}
