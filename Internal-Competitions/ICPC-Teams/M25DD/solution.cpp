// M25DD Easy Decryption
// Cipher: C[i] = M[P[i]] xor X[i], with unknown permutation P of
// 0..N-1 and unknown boolean X; at most 10 calls to encrypt,
// N <= 512.
//
// Recovery in exactly 10 calls:
//  1. Encrypt the all-zero message: C = X directly.
//  2. Nine more calls recover P: in call k (k = 0..8) submit the
//     message whose j-th bit is bit k of j. Then
//     C[i] xor X[i] = M[P[i]] = bit k of P[i], so the nine answers
//     spell out every P[i] in binary (512 <= 2^9).
//
// The declarations below follow the signatures printed in the
// statement; the judge's template provides the definitions of
// encrypt() and report() and calls recover() once.
#include <bits/stdc++.h>
using namespace std;

vector<bool> encrypt(vector<bool> M);            // provided by the grader
void report(vector<int> P, vector<bool> X);      // provided by the grader

void recover(int N) {
    vector<bool> zero(N, false);
    vector<bool> X = encrypt(zero);
    vector<int> P(N, 0);
    vector<bool> M(N);
    for (int k = 0; k < 9; k++) {
        for (int j = 0; j < N; j++) M[j] = (j >> k) & 1;
        vector<bool> C = encrypt(M);
        for (int i = 0; i < N; i++)
            if (C[i] ^ X[i]) P[i] |= (1 << k);
    }
    report(P, X);
}
