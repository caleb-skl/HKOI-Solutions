// PL21C - Copy of the String
// Turn T into S. Without reordering the cost is
// sum |T_i - S_i|. With one reorder (cost K) the
// characters of T can be matched to those of S
// optimally: for two multisets on the alphabet line the
// minimum of sum |c - c'| over bijections is the earth
// mover distance, computed from the letter counts by
// accumulating the surplus across each gap between
// consecutive letters. Answer = min(direct, K + EMD).
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long N, K;
	if (!(cin >> N >> K)) return 0;
	string S, T;
	cin >> S >> T;
	long long direct = 0;
	long long cs[26] = {}, ct[26] = {};
	for (long long i = 0; i < N; i++) {
		direct += llabs((long long)(T[i] - S[i]));
		cs[S[i] - 'a']++;
		ct[T[i] - 'a']++;
	}
	long long emd = 0, surplus = 0;
	for (int c = 0; c < 25; c++) {
		surplus += ct[c] - cs[c]; // net chars that must cross gap c -> c+1
		emd += llabs(surplus);
	}
	long long ans = min(direct, K + emd);
	cout << ans << "\n";
	return 0;
}
