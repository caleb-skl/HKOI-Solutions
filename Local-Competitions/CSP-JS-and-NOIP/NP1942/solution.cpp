#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007LL;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("sum.in", "r", stdin)) return 0;
    if (!freopen("sum.out", "w", stdout)) return 0;
    int n;
    if (!(cin >> n)) return 0;
    vector<long long> a(n + 1), b(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= n; i++) cin >> b[i];
    auto mul = [&](long long x, long long y) {
        return (long long)((__int128)x * y % MOD);
    };
    long long A = 0, B = 0;          // prefix sums A_r, B_r (mod MOD)
    long long SA = 0, SB = 0, SAB = 0; // sums of A_k, B_k, A_k*B_k for k < r
    long long ans = 0;
    for (int r = 1; r <= n; r++) {
        A = (A + a[r]) % MOD;
        B = (B + b[r]) % MOD;
        long long term = mul(mul(r % MOD, A), B);
        term = (term - mul(B, SA) + MOD) % MOD;
        term = (term - mul(A, SB) + MOD) % MOD;
        term = (term + SAB) % MOD;
        ans = (ans + term) % MOD;
        SA = (SA + A) % MOD;
        SB = (SB + B) % MOD;
        SAB = (SAB + mul(A, B)) % MOD;
    }
    cout << ans % MOD << "\n";
    return 0;
}
