#include <bits/stdc++.h>
using namespace std;
using u64 = uint64_t;

int N, K;
string S;
long long Dglob;
vector<long long> powM, Pm;
long long M2glob;
vector<char> farOK;
vector<int> G; // class positions (ascending), G[0] = 0, G.back() = N

bool cond2(int j, int i) { // substring S[j..i-1] mod M2 == 0
    if (M2glob == 1) return true;
    long long v = (Pm[i] - Pm[j] * powM[i - j]) % M2glob;
    if (v < 0) v += M2glob;
    return v == 0;
}

int Lg;
int W; // bitset words for counts 0..K
using Bits = vector<u64>;
Bits newBits() { return Bits(W, 0); }
void orInto(Bits& dst, const Bits& src) { for (int w = 0; w < W; w++) dst[w] |= src[w]; }
Bits shifted(const Bits& src) { // << 1, masked to K bits
    Bits r(W, 0);
    for (int w = W - 1; w >= 1; w--) r[w] = (src[w] << 1) | (src[w - 1] >> 63);
    r[0] = src[0] << 1;
    int excess = W * 64 - (K + 1);
    if (excess > 0) r[W - 1] &= (~0ULL >> excess);
    return r;
}
bool getBit(const Bits& b, int k) { return (b[k >> 6] >> (k & 63)) & 1ULL; }

struct Checkpoint {
    int t0 = 0;              // first class index of the segment
    Bits farOR, POR;         // states before computing dp[t0]
    int farPtr = 0;
    vector<int> winIdx;      // class indices (< t0) whose dp is stored in win
    vector<Bits> win;
};
struct SegResult {
    vector<Bits> dp;         // for class indices [t0, t1]
    Bits farOR, POR;
    int farPtr = 0;
};

SegResult computeSegment(const Checkpoint& cp, int t1) {
    int t0 = cp.t0;
    SegResult res;
    res.dp.assign(t1 - t0 + 1, newBits());
    // extended dp access: window + segment
    auto getDP = [&](int s) -> const Bits& {
        if (s >= t0) return res.dp[s - t0];
        // binary search in window
        int lo = 0, hi = (int)cp.winIdx.size() - 1;
        while (lo <= hi) {
            int mid = (lo + hi) / 2;
            if (cp.winIdx[mid] == s) return cp.win[mid];
            if (cp.winIdx[mid] < s) lo = mid + 1; else hi = mid - 1;
        }
        static Bits empty;
        empty.assign(W, 0);
        return empty; // should not happen
    };
    Bits farOR = cp.farOR, POR = cp.POR;
    int farPtr = cp.farPtr;
    for (int t = t0; t <= t1; t++) {
        int gi = G[t];
        while (farPtr < t && G[farPtr] <= gi - Lg) { orInto(farOR, getDP(farPtr)); farPtr++; }
        Bits dp = newBits();
        if (t == 0) {
            dp[0] = 1;
        } else {
            Bits acc = newBits();
            if (farOK[gi]) acc = farOR;
            for (int s = t - 1; s >= 0 && G[s] > gi - Lg; s--) {
                if (cond2(G[s], gi)) orInto(acc, getDP(s));
            }
            dp = shifted(acc);
        }
        res.dp[t - t0] = dp;
        orInto(POR, dp);
    }
    res.farOR = farOR; res.POR = POR; res.farPtr = farPtr;
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long D;
    if (!(cin >> N)) return 0;
    cin >> S >> K >> D;
    Dglob = D;
    long long tmp = D, M2 = 1;
    int a = 0, b = 0;
    while (tmp % 2 == 0) { tmp /= 2; M2 *= 2; a++; }
    while (tmp % 5 == 0) { tmp /= 5; M2 *= 5; b++; }
    long long Dp = tmp;
    Lg = max(a, b);
    M2glob = M2;
    vector<long long> powP(N + 1), Pp(N + 1, 0);
    powM.assign(N + 1, 0); Pm.assign(N + 1, 0);
    powP[0] = Dp == 1 ? 0 : 1 % Dp;
    for (int i = 1; i <= N; i++) powP[i] = Dp == 1 ? 0 : (powP[i - 1] * 10) % Dp;
    powM[0] = M2 == 1 ? 0 : 1 % M2;
    for (int i = 1; i <= N; i++) powM[i] = M2 == 1 ? 0 : (powM[i - 1] * 10) % M2;
    for (int i = 1; i <= N; i++) {
        int d = S[i - 1] - '0';
        if (Dp > 1) Pp[i] = (Pp[i - 1] * 10 + d) % Dp;
        if (M2 > 1) Pm[i] = (Pm[i - 1] * 10 + d) % M2;
    }
    for (int i = 0; i <= N; i++) {
        long long v = Dp == 1 ? 0 : (Pp[i] * powP[N - i]) % Dp;
        if (v == 0) G.push_back(i);
    }
    if (G.empty() || G.back() != N) { cout << "Impossible\n"; return 0; }
    int m = (int)G.size();
    if (K > m - 1) { cout << "Impossible\n"; return 0; }
    farOK.assign(N + 1, 0);
    for (int i = 0; i <= N; i++) {
        if (Lg == 0) farOK[i] = 1;
        else if (i >= Lg) farOK[i] = cond2(i - Lg, i) ? 1 : 0;
    }
    W = K / 64 + 1;
    const int B = 384;
    int nSeg = (m + B - 1) / B;
    vector<Checkpoint> ckpts;
    ckpts.reserve(nSeg);
    Checkpoint cur;
    cur.t0 = 0; cur.farOR = newBits(); cur.POR = newBits(); cur.farPtr = 0;
    SegResult last;
    vector<Bits> prevSegDP;
    int prevSegT0 = 0;
    for (int q = 0; q < nSeg; q++) {
        int t0 = q * B, t1 = min(m - 1, t0 + B - 1);
        cur.t0 = t0;
        ckpts.push_back(cur);
        last = computeSegment(cur, t1);
        // build next checkpoint
        Checkpoint nxt;
        nxt.farOR = last.farOR; nxt.POR = last.POR; nxt.farPtr = last.farPtr;
        // window: last up-to-Lg class positions before t1+1, from prevSegDP/last.dp
        vector<int> idxs;
        vector<Bits> bits;
        auto addFrom = [&](const vector<Bits>& arr, int arrT0, int from, int to) {
            for (int s = from; s <= to; s++) { idxs.push_back(s); bits.push_back(arr[s - arrT0]); }
        };
        int need = Lg;
        int takeFromLast = min(need, (int)last.dp.size());
        // collect candidates in order: previous segment tail then last segment
        vector<int> allIdx;
        vector<Bits> allBits;
        if (q > 0) {
            for (size_t i = 0; i < prevSegDP.size(); i++) { allIdx.push_back(prevSegT0 + (int)i); allBits.push_back(prevSegDP[i]); }
        }
        for (size_t i = 0; i < last.dp.size(); i++) { allIdx.push_back(t0 + (int)i); allBits.push_back(last.dp[i]); }
        int take = min(need, (int)allIdx.size());
        nxt.winIdx.assign(allIdx.end() - take, allIdx.end());
        nxt.win.assign(allBits.end() - take, allBits.end());
        prevSegDP = last.dp; prevSegT0 = t0;
        cur = std::move(nxt);
    }
    if (!getBit(last.dp[m - 1 - (nSeg - 1) * B], K)) { cout << "Impossible\n"; return 0; }
    // ---- reconstruction ----
    vector<int> cuts;
    cuts.push_back(N);
    int t = m - 1, k = K;
    // segment cache
    int cacheSeg = -1;
    SegResult cache;
    auto loadSeg = [&](int q) -> const SegResult& {
        if (cacheSeg != q) {
            int t0 = q * B, t1 = min(m - 1, t0 + B - 1);
            cache = computeSegment(ckpts[q], t1);
            cacheSeg = q;
        }
        return cache;
    };
    auto dpAt = [&](int s) -> const Bits& {
        int q = s / B;
        const SegResult& sg = loadSeg(q);
        return sg.dp[s - q * B];
    };
    while (k >= 1) {
        int gi = G[t];
        int found = -1;
        // near predecessors first (any valid one), then far via POR binary search
        for (int s = t - 1; s >= 0 && G[s] > gi - Lg; s--) {
            if (cond2(G[s], gi) && getBit(dpAt(s), k - 1)) { found = s; break; }
        }
        if (found < 0 && farOK[gi]) {
            // far predecessors: s <= smax with bit k-1 in dp[s]
            int smax = upper_bound(G.begin(), G.begin() + t, gi - Lg) - G.begin() - 1;
            if (smax >= 0) {
                // check prefix OR up to smax contains bit k-1
                int q = smax / B;
                Bits por = ckpts[q].POR;
                const SegResult& sg = loadSeg(q);
                for (int s = q * B; s <= smax; s++) orInto(por, sg.dp[s - q * B]);
                if (getBit(por, k - 1)) {
                    // binary search first segment whose POR gains the bit
                    int lo = 0, hi = q;
                    auto porUpTo = [&](int qq) -> Bits { // OR of dp over segments [0, qq)
                        return ckpts[qq].POR;
                    };
                    while (lo < hi) {
                        int mid = (lo + hi) / 2;
                        if (getBit(porUpTo(mid + 1), k - 1)) hi = mid; else lo = mid + 1;
                    }
                    int seg = lo;
                    const SegResult& sg2 = loadSeg(seg);
                    int start = seg * B, end = min(smax, start + B - 1);
                    for (int s = end; s >= start; s--) {
                        if (getBit(sg2.dp[s - start], k - 1)) { found = s; break; }
                    }
                }
            }
        }
        if (found < 0) { cout << "Impossible\n"; return 0; } // should not happen
        cuts.push_back(G[found]);
        t = found; k--;
    }
    reverse(cuts.begin(), cuts.end());
    for (size_t i = 1; i < cuts.size(); i++) {
        cout << S.substr(cuts[i - 1], cuts[i] - cuts[i - 1]) << "\n";
    }
    return 0;
}
