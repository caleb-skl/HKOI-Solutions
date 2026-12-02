// M1905 Zero and His Dice
// N fair dice, sum S; the last dot lands on finger
// ((S - 1) mod 5) + 1.  Counting sums by their residue
// mod 5: the transition adds faces 1..6 with residues
// 1,2,3,4,0,1, a circulant whose eigenvalues over the 5th
// roots of unity are lambda_0 = 6 and lambda_k = omega^k
// (k = 1..4).  Hence count(S = r mod 5) is (6^N + 4)/5
// when r = N mod 5 and (6^N - 1)/5 otherwise.  N arrives
// as a decimal string of up to a million digits, so 6^N
// mod 1e9+7 and N mod 5 are computed digit by digit.
#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007LL;

long long modpow(long long b, long long e) {
    long long r = 1;
    while (e) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string ns;
    if (!(cin >> ns)) return 0;
    long long pow6 = 1;
    long long nmod5 = 0;
    for (char c : ns) {
        int d = c - '0';
        pow6 = modpow(pow6, 10) * modpow(6, d) % MOD;
        nmod5 = (nmod5 * 10 + d) % 5;
    }
    long long inv5 = modpow(5, MOD - 2);
    long long invPow6 = modpow(pow6, MOD - 2);
    long long hi = (pow6 + 4) * inv5 % MOD * invPow6 % MOD; // r = N mod 5
    long long lo = (pow6 - 1 + MOD) * inv5 % MOD * invPow6 % MOD;
    for (int i = 1; i <= 5; i++) {
        int r = i % 5; // finger i <-> S = i (mod 5); finger 5 <-> S = 0
        cout << (r == nmod5 ? hi : lo) << "\n";
    }
    return 0;
}
