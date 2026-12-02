// J144 Fair Santa Claus: choose A of the presents 1..N for Alice
// minimising |a - b|. The sums of A-element subsets of {1..N}
// form the whole interval [A(A+1)/2, A(2N-A+1)/2] (exchange
// argument), so the best sum is the clamp of floor(Total/2) into
// that interval. Construction: with a_1 < ... < a_A and
// b_j = a_j - j, the b_j are weakly increasing between 0 and
// N - A and sum to S - A(A+1)/2; fill them greedily from the
// largest index down.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long N, A, B;
	if (!(cin >> N >> A >> B)) return 0;
	long long total = N * (N + 1) / 2;
	long long minSum = A * (A + 1) / 2;
	long long maxSum = A * (2 * N - A + 1) / 2;
	long long S = total / 2;
	if (S < minSum) S = minSum;
	if (S > maxSum) S = maxSum;
	long long D = S - minSum; // sum of b_j
	vector<long long> b(A + 1, 0); // 1-indexed
	long long cap = N - A, rem = D;
	for (long long j = A; j >= 1; j--) {
		b[j] = min(cap, rem);
		cap = b[j];
		rem -= b[j];
	}
	vector<char> isAlice(N + 1, 0);
	for (long long j = 1; j <= A; j++) isAlice[b[j] + j] = 1;
	bool first = true;
	for (long long v = 1; v <= N; v++) if (isAlice[v]) {
		if (!first) cout << ' ';
		first = false;
		cout << v;
	}
	cout << "\n";
	first = true;
	for (long long v = 1; v <= N; v++) if (!isAlice[v]) {
		if (!first) cout << ' ';
		first = false;
		cout << v;
	}
	cout << "\n";
	return 0;
}
