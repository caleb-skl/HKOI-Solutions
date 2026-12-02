#include <bits/stdc++.h>
using namespace std;

static long long overlap1d(long long a0, long long a1, long long b0, long long b1) {
    long long v = min(a1, b1) - max(a0, b0);
    return v > 0 ? v : 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long H[3], W[3];
    for (int i = 0; i < 3; i++) if (!(cin >> H[i] >> W[i])) return 0;
    // Rectangle 0 is fixed at (0,0). For the other two, an optimal
    // placement exists where every horizontal offset is at an "alignment"
    // with rectangle 0 or with the other rectangle (union area is
    // piecewise linear in each offset; breakpoints are edge alignments).
    auto alignSet = [&](int a, int b) {
        // offsets of b relative to a: right-edge-to-left, left-left,
        // right-right, left-edge-to-right
        return vector<long long>{-W[b], 0, W[a] - W[b], W[a]};
    };
    auto alignSetH = [&](int a, int b) {
        return vector<long long>{-H[b], 0, H[a] - H[b], H[a]};
    };
    vector<long long> candX[3], candY[3];
    candX[0] = {0};
    candY[0] = {0};
    {
        auto a01 = alignSet(0, 1), a02 = alignSet(0, 2), a12 = alignSet(1, 2), a21 = alignSet(2, 1);
        vector<long long> s1 = a01, s2 = a02;
        for (long long a : a02) for (long long b : a21) s1.push_back(a + b);
        for (long long a : a01) for (long long b : a12) s2.push_back(a + b);
        sort(s1.begin(), s1.end());
        s1.erase(unique(s1.begin(), s1.end()), s1.end());
        sort(s2.begin(), s2.end());
        s2.erase(unique(s2.begin(), s2.end()), s2.end());
        candX[1] = s1;
        candX[2] = s2;
    }
    {
        auto a01 = alignSetH(0, 1), a02 = alignSetH(0, 2), a12 = alignSetH(1, 2), a21 = alignSetH(2, 1);
        vector<long long> s1 = a01, s2 = a02;
        for (long long a : a02) for (long long b : a21) s1.push_back(a + b);
        for (long long a : a01) for (long long b : a12) s2.push_back(a + b);
        sort(s1.begin(), s1.end());
        s1.erase(unique(s1.begin(), s1.end()), s1.end());
        sort(s2.begin(), s2.end());
        s2.erase(unique(s2.begin(), s2.end()), s2.end());
        candY[1] = s1;
        candY[2] = s2;
    }
    long long A[3];
    for (int i = 0; i < 3; i++) A[i] = H[i] * W[i];
    long long best = A[0] + A[1] + A[2];
    long long xs[3] = {0, 0, 0}, ys[3] = {0, 0, 0};
    for (long long dx1 : candX[1]) for (long long dx2 : candX[2])
    for (long long dy1 : candY[1]) for (long long dy2 : candY[2]) {
        xs[1] = dx1; xs[2] = dx2;
        ys[1] = dy1; ys[2] = dy2;
        long long ov[3], triple;
        int idx = 0;
        for (int i = 0; i < 3; i++)
            for (int j = i + 1; j < 3; j++) {
                ov[idx++] = overlap1d(xs[i], xs[i] + W[i], xs[j], xs[j] + W[j]) *
                            overlap1d(ys[i], ys[i] + H[i], ys[j], ys[j] + H[j]);
            }
        long long tx = min({xs[0] + W[0], xs[1] + W[1], xs[2] + W[2]}) - max({xs[0], xs[1], xs[2]});
        long long ty = min({ys[0] + H[0], ys[1] + H[1], ys[2] + H[2]}) - max({ys[0], ys[1], ys[2]});
        triple = (tx > 0 && ty > 0) ? tx * ty : 0;
        long long uni = A[0] + A[1] + A[2] - ov[0] - ov[1] - ov[2] + triple;
        if (uni < best) best = uni;
    }
    cout << best << "\n";
    return 0;
}
