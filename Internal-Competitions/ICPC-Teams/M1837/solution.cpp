// M1837 Grid Exploration
// Total steps K = 86400 * M. Position j of S is executed
// c_j = K/N + (j < K mod N) times, so the endpoint is
// sum_j c_j * dir(S[j]). With s = A + B and d = A - B (row,
// column sums), each position contributes c_j * (sigma, tau)
// where (sigma, tau) ranges over all four sign pairs (one per
// direction), independently for s and d. Hence s and d range
// independently over Sset = {K - 2t : t a subset sum of the
// c_j}, all of the same parity, and the number of endpoints
// is |Sset|^2. Subset sums of {q+1 (x r), q (x N-r)} are the
// disjoint intervals [q w + u_min(w), q w + u_max(w)] for
// w = 0..N, with u_min(w) = max(0, w - (N - r)) and
// u_max(w) = min(r, w).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        long long N, M;
        cin >> N >> M;
        long long K = 86400LL * M;
        long long q = K / N, r = K % N;
        long long cnt = 0;
        for (long long w = 0; w <= N; w++) {
            long long umin = max(0LL, w - (N - r));
            long long umax = min(r, w);
            cnt += umax - umin + 1;
        }
        __int128 ans = (__int128)cnt * cnt;
        long long out = (long long)ans;  // <= (86400*10000+1)^2 < 2^63
        cout << out << "\n";
    }
    return 0;
}
