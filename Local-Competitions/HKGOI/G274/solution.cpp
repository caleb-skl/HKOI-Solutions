// G274 Stack or Queue?
// One SWAP permutes the book slots. By mode pair:
//  - Stack/Stack: the same book goes A -> B -> A; identity.
//  - Queue/Stack: B is unchanged; A rotates by one. The cycle is
//    A's slots in travel order A_1, A_N, A_{N-1}, ..., A_2.
//  - Stack/Queue: A_1..A_{N-1} are fixed; the cycle in travel
//    order is A_N, B_M, B_{M-1}, ..., B_1 (length M+1).
//  - Queue/Queue: one cycle through all slots in travel order
//    A_1, B_M, ..., B_1, A_N, A_{N-1}, ..., A_2 (length N+M).
// After t SWAPs each cycle's books have rotated by t along the
// cycle, so the recorded sequences return iff the value sequence
// around the cycle is invariant under rotation by t. The answer
// is the minimal period of that sequence (found with KMP; the
// minimal period divides the cycle length when rotation
// invariance holds, and equals the length otherwise).
#include <bits/stdc++.h>
using namespace std;
static long long minPeriod(const vector<int> &v) {
	int L = (int)v.size();
	if (L == 0) return 1;
	vector<int> pi(L, 0);
	for (int i = 1; i < L; i++) {
		int j = pi[i - 1];
		while (j > 0 && v[i] != v[j]) j = pi[j - 1];
		if (v[i] == v[j]) j++;
		pi[i] = j;
	}
	int p = L - pi[L - 1];
	return (L % p == 0) ? p : L;
}
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, M;
	if (!(cin >> N >> M)) return 0;
	vector<int> A(N), B(M);
	for (auto &x : A) cin >> x;
	for (auto &x : B) cin >> x;
	string S, T;
	cin >> S >> T;
	bool aStack = (S == "Stack"), bStack = (T == "Stack");
	vector<int> v;
	if (aStack && bStack) {
		cout << 1 << "\n";
		return 0;
	} else if (!aStack && bStack) {
		// A rotates: travel order A_1, A_N, A_{N-1}, ..., A_2
		v.push_back(A[0]);
		for (int i = N - 1; i >= 1; i--) v.push_back(A[i]);
	} else if (aStack && !bStack) {
		// cycle A_N, B_M, ..., B_1
		v.push_back(A[N - 1]);
		for (int i = M - 1; i >= 0; i--) v.push_back(B[i]);
	} else {
		// cycle A_1, B_M, ..., B_1, A_N, ..., A_2
		v.push_back(A[0]);
		for (int i = M - 1; i >= 0; i--) v.push_back(B[i]);
		for (int i = N - 1; i >= 1; i--) v.push_back(A[i]);
	}
	cout << minPeriod(v) << "\n";
	return 0;
}
