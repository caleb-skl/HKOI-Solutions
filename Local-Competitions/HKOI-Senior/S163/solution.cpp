// S163 Arithmetic Sequence
// Construct N distinct values in [1, R] with no three-term arithmetic
// progression as a subsequence. Take the permutation of [1, R] defined
// recursively: odds first (2*pi(ceil(R/2)) - 1), then evens
// (2*pi(floor(R/2))). In any triple a, b, c in this order with
// 2b = a + c: a and c have the same parity (their sum is even), so the
// triple lies entirely in the odds block or the evens block and reduces
// to a smaller instance; mixed parity would force the even term before
// the odd one, which the block order forbids. Any prefix of the
// permutation (length N <= R) is therefore valid.
#include <bits/stdc++.h>
using namespace std;

static vector<int> build(int n) {
	if (n == 1) return {1};
	vector<int> odd = build((n + 1) / 2);
	vector<int> even = build(n / 2);
	vector<int> res;
	res.reserve(n);
	for (int x : odd) res.push_back(2 * x - 1);
	for (int x : even) res.push_back(2 * x);
	return res;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int R, N;
	if (!(cin >> R >> N)) return 0;
	vector<int> perm = build(R);
	for (int i = 0; i < N; i++) {
		if (i) cout << ' ';
		cout << perm[i];
	}
	cout << "\n";
	return 0;
}
