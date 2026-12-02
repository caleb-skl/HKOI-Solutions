#include <bits/stdc++.h>
using namespace std;

// PC2412: only the total cost S = sum of C matters. In a
// chain of m successful attempts (each at least 1 second
// faster than the previous best, times being integers
// >= T), the earnings are K + 2K + ... + 2^(m-1) K =
// K (2^m - 1), and the total time is at least
// T + (T + 1) + ... + (T + m - 1) = m T + m (m - 1) / 2,
// achieved by finishing in T + m - 1, T + m - 2, ..., T
// seconds. Failed attempts only waste time, so the answer
// uses the smallest m with K (2^m - 1) >= S.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    long long K, T;
    if (!(cin >> N >> K >> T)) return 0;
    long long S = 0;
    for (int i = 0; i < N; i++) {
        long long c; cin >> c; S += c;
    }
    long long m = 0;
    __int128 earned = 0;
    while (earned < S) {
        m++;
        earned = (__int128)K * (((__int128)1 << m) - 1);
        if (m > 120) break;  // unreachable under the constraints
    }
    __int128 ans = (__int128)m * T + (__int128)m * (m - 1) / 2;
    long long out = (long long)ans;
    cout << out << "\n";
    return 0;
}
