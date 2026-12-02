// S131 Bacteria Research
// Genes are digit strings (input may show leading zeros, e.g. 09); a
// bacterium is the concatenation of one A gene and one B gene, read as
// a number. N <= 7, so all N! pairings are enumerated; keep one with
// the maximum GCD of the N bacterium values.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	vector<string> A(N), B(N);
	for (auto &s : A) cin >> s;
	for (auto &s : B) cin >> s;
	vector<int> perm(N);
	iota(perm.begin(), perm.end(), 0);
	long long bestG = -1;
	vector<long long> bestVals;
	do {
		vector<long long> vals(N);
		long long g = 0;
		for (int i = 0; i < N; i++) {
			vals[i] = stoll(A[i] + B[perm[i]]);
			g = std::gcd(g, vals[i]);
		}
		if (g > bestG) { bestG = g; bestVals = vals; }
	} while (next_permutation(perm.begin(), perm.end()));
	cout << bestG << "\n";
	for (long long v : bestVals) cout << v << "\n";
	return 0;
}
