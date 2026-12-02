// PL22J - Just Another FFT Problem
// ans = sum_i A_i M^{i-1} where A_i counts the pairs
// (k, j) with S_k = T_j and k + j - 1 = i. Hence
// ans = sum over matching pairs M^{k+j-2}
//     = sum_c (sum_{k: S_k = c} M^{k-1}) (sum_{j: T_j = c} M^{j-1}),
// evaluated directly in O(|S| + |T|). No FFT is needed.
#include <bits/stdc++.h>
using namespace std;
const long long MOD = 998244353;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	string S, T;
	if (!getline(cin, S)) return 0;
	getline(cin, T);
	long long M;
	cin >> M;
	long long m = M % MOD;
	long long PS[26] = {}, PT[26] = {};
	long long pw = 1;
	for (char ch : S) {
		PS[ch - 'a'] = (PS[ch - 'a'] + pw) % MOD;
		pw = pw * m % MOD;
	}
	pw = 1;
	for (char ch : T) {
		PT[ch - 'a'] = (PT[ch - 'a'] + pw) % MOD;
		pw = pw * m % MOD;
	}
	long long ans = 0;
	for (int c = 0; c < 26; c++) ans = (ans + PS[c] * PT[c]) % MOD;
	cout << ans << '\n';
	return 0;
}
