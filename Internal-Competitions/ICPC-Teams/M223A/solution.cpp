// M223A Assembling Coloured Blocks
// Columns of heights H_i form a grid graph, which is bipartite:
// within a maximal run (segment) of non-zero columns the proper
// 2-colouring is forced up to a flip, because the bottom row
// joins the segment and every column hangs off its bottom cell.
// For a segment, let X = number of red blocks when the first
// column's bottom is red (bottoms then alternate along the
// segment, and each column alternates upwards: a column with
// bottom colour c contributes ceil(H/2) blocks of colour c and
// floor(H/2) of the other). Flipping gives total - X reds, so
// each segment changes the red count by Delta = (total - X) - X,
// and Delta = sum over the segment's columns of +/- (H_i mod 2)
// (sign depending on the column's parity within the segment) —
// in particular |Delta| <= segment length. Choosing flips to hit
// the required red total R is therefore a subset-sum over small
// integers, solved with bitset DP over the range [-N, N] and
// backtracking; zero columns print 'X'.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<long long> H(N);
    for (int i = 0; i < N; i++) cin >> H[i];
    long long R, B;
    cin >> R >> B;
    struct SegInfo { int l, r; long long delta; };
    vector<SegInfo> segs;
    long long base = 0;  // reds if every segment is unflipped
    for (int i = 0; i < N; ) {
        if (H[i] == 0) { i++; continue; }
        int l = i;
        while (i < N && H[i] > 0) i++;
        int r = i - 1;
        long long X = 0, tot = 0, delta = 0;
        for (int j = l; j <= r; j++) {
            long long odd = (H[j] + 1) / 2;   // cells sharing the bottom colour
            long long even = H[j] / 2;
            tot += H[j];
            if ((j - l) % 2 == 0) { X += odd; delta -= (H[j] & 1LL); }
            else { X += even; delta += (H[j] & 1LL); }
            // delta accumulates (Y - X) contribution: for j-l even,
            // flip changes reds by even - odd = -(H mod 2); else odd - even.
        }
        base += X;
        segs.push_back({l, r, delta});
    }
    long long need = R - base;  // required sum of chosen deltas
    int S = (int)segs.size();
    int OFF = N + 2;
    int W = 2 * N + 5;
    vector<vector<unsigned long long>> bits(S + 1, vector<unsigned long long>((W + 63) / 64, 0));
    auto setBit = [&](int s, int idx) { bits[s][idx >> 6] |= 1ULL << (idx & 63); };
    auto getBit = [&](int s, int idx) -> bool {
        if (idx < 0 || idx >= W) return false;
        return (bits[s][idx >> 6] >> (idx & 63)) & 1ULL;
    };
    setBit(0, OFF);
    for (int s = 0; s < S; s++) {
        int d = (int)segs[s].delta;
        for (int idx = 0; idx < W; idx++) if (getBit(s, idx)) {
            setBit(s + 1, idx);
            setBit(s + 1, idx + d);
        }
    }
    if (need < -OFF || need > OFF || !getBit(S, (int)need + OFF)) {
        cout << "Impossible\n";
        return 0;
    }
    vector<char> flipped(S, 0);
    long long cur = need;
    for (int s = S; s >= 1; s--) {
        if (getBit(s - 1, (int)cur + OFF)) {
            flipped[s - 1] = 0;
        } else {
            flipped[s - 1] = 1;
            cur -= segs[s - 1].delta;
        }
    }
    string ans(N, 'X');
    for (int s = 0; s < S; s++) {
        for (int j = segs[s].l; j <= segs[s].r; j++) {
            bool red = (((j - segs[s].l) % 2) == 0) != flipped[s];
            ans[j] = red ? 'R' : 'B';
        }
    }
    cout << ans << "\n";
    return 0;
}
