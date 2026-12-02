// M1733 Building on Fire
// Person i jumps at time t_i from floor x_i; Spiderman must be
// at some y_i <= x_i at time t_i, moving at speed <= 1 from
// y_0 = K+1 at time 0, and loses x_i - y_i. Maximising the sum
// of y_i under the caps and the Lipschitz constraints
// |y_i - y_j| <= |t_i - t_j|: the feasible set is closed under
// pointwise maximum, and the pointwise maximum is
// y*_i = min( (K+1) + t_i, min_j (x_j + |t_i - t_j|) ),
// computed with one prefix-minimum and one suffix-minimum
// pass. Answer = sum x_i - sum y*_i.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    long long K;
    if (!(cin >> N >> M >> K)) return 0;
    vector<long long> t(M), x(M);
    for (int i = 0; i < M; i++) cin >> t[i] >> x[i];
    vector<long long> suf(M + 1, (long long)4e18);
    for (int i = M - 1; i >= 0; i--) suf[i] = min(suf[i + 1], x[i] + t[i]);
    long long pre = (long long)4e18;
    long long sumX = 0, sumY = 0;
    for (int i = 0; i < M; i++) {
        pre = min(pre, x[i] - t[i]);
        long long y = min(K + 1 + t[i], min(t[i] + pre, suf[i] - t[i]));
        sumX += x[i];
        sumY += y;
    }
    cout << sumX - sumY << "\n";
    return 0;
}
