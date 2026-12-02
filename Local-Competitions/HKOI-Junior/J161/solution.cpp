// J161 Model Answer: find a key M with score_Alice >= P and
// score_Bob, score_Carlos <= P - 1. Start from the baseline
// M = Alice's answers (her score N; Bob matches her on the
// all-equal and AB-pair positions, Carlos on all-equal and
// AC-pair positions). Flipping a position away from Alice's
// letter costs 1 of her score (budget N - P). All-equal flips
// reduce both rivals; pair flips to the unused third letter
// reduce one rival; pair flips to the odd person's letter reduce
// one rival while raising the other (usable against slack).
// Greedy: all-equal flips first, then third-letter flips, then
// cross flips; verify the constructed key before printing.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, P;
	if (!(cin >> N >> P)) return 0;
	string A, B, C;
	cin >> A >> B >> C;
	vector<int> idx3, idxXY, idxXZ; // positions by type
	long long n3 = 0, nXY = 0, nXZ = 0;
	for (int i = 0; i < N; i++) {
		if (A[i] == B[i] && B[i] == C[i]) { idx3.push_back(i); n3++; }
		else if (A[i] == B[i]) { idxXY.push_back(i); nXY++; }
		else if (A[i] == C[i]) { idxXZ.push_back(i); nXZ++; }
	}
	long long Sy0 = n3 + nXY, Sz0 = n3 + nXZ;
	long long ry = Sy0 - (P - 1), rz = Sz0 - (P - 1), budget = N - P;
	long long a = 0;
	if (ry > 0 || rz > 0) a = min(n3, max({ry, rz, 0LL}));
	ry -= a; rz -= a;
	long long b = min(nXY, max(ry, 0LL)); ry -= b;
	long long c = min(nXZ, max(rz, 0LL)); rz -= c;
	long long d = 0, e = 0;
	if (ry > 0 && rz <= 0) { d = min(nXY - b, -rz); ry -= d; rz += d; }
	if (rz > 0 && ry <= 0) { e = min(nXZ - c, -ry); rz -= e; ry += e; }
	if (ry > 0 || rz > 0 || a + b + c + d + e > budget) {
		cout << "Impossible\n";
		return 0;
	}
	string M = A;
	auto thirdLetter = [&](int i) {
		for (char ch : {'A', 'B', 'C'})
			if (ch != A[i] && ch != B[i] && ch != C[i]) return ch;
		return 'A'; // unreachable for pair types
	};
	long long t = 0;
	for (long long j = 0; j < a; j++) {
		int i = idx3[(size_t)j];
		M[i] = (A[i] == 'A' ? 'B' : 'A');
	}
	t = 0;
	for (int i : idxXY) {
		if (t < b) M[i] = thirdLetter(i);
		else if (t < b + d) M[i] = C[i];
		t++;
	}
	t = 0;
	for (int i : idxXZ) {
		if (t < c) M[i] = thirdLetter(i);
		else if (t < c + e) M[i] = B[i];
		t++;
	}
	// verify
	long long sa = 0, sb = 0, sc = 0;
	for (int i = 0; i < N; i++) {
		if (M[i] == A[i]) sa++;
		if (M[i] == B[i]) sb++;
		if (M[i] == C[i]) sc++;
	}
	if (sa < P || sb > P - 1 || sc > P - 1) {
		cout << "Impossible\n";
		return 0;
	}
	cout << M << "\n";
	return 0;
}
