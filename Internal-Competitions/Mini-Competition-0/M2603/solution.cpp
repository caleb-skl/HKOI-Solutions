// M2603 Revolving Hearts
// Hearts move clockwise on a ring, one cell per second while
// their duration lasts, blocked by the heart ahead (with the
// simultaneous-vacating exception).  In unrolled coordinates
// the dynamics are pos_i(t+1) = min(pos_i(t) + active_i(t+1),
// pos_{i+1}(t+1) - 1), whose closed form is
//   pos_i(T) = min_{0<=k<N} ( X_{i+k} + min(T, D_{i+k}) - k ),
// indices taken on the ring unrolled by +M per lap.  With
// Z_j = X_j + min(T, D_j) - j on the doubled array this is a
// sliding-window minimum: pos_i = i + min_{j in [i, i+N)} Z_j,
// computed with a deque in O(N).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    long long M, T;
    if (!(cin >> N >> M >> T)) return 0;
    vector<long long> X(N), D(N);
    for (auto& x : X) cin >> x;
    for (auto& d : D) cin >> d;
    int W = 2 * N;
    vector<long long> Z(W);
    for (int j = 0; j < W; j++) {
        long long xj = X[j % N] + (j / N) * M;
        long long aj = min(T, D[j % N]);
        Z[j] = xj + aj - j;
    }
    deque<int> dq;
    vector<long long> pos(N);
    for (int j = 0; j < W; j++) {
        while (!dq.empty() && Z[dq.back()] >= Z[j]) dq.pop_back();
        dq.push_back(j);
        if (dq.front() <= j - N) dq.pop_front();
        if (j >= N - 1) {
            int i = j - (N - 1);
            if (i < N) pos[i] = (long long)i + Z[dq.front()];
        }
    }
    for (int i = 0; i < N; i++) {
        long long p = (pos[i] - 1) % M + 1;
        if (i) cout << ' ';
        cout << p;
    }
    cout << "\n";
    return 0;
}
