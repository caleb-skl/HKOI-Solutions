#include <bits/stdc++.h>
using namespace std;

// PC2325: array with point assignment, range assignment,
// and walk queries: for [l, r] output the average of
// a_i / max(a_l..a_i) over i in [l, r].
// Square-root decomposition. Each block precomputes its
// internal prefix maxima ("leaders", strictly increasing
// values), prefix sums of a, and for each leader the walk
// sum of the block suffix starting at that leader. A
// middle block of a walk is then answered in O(log B):
// elements before the first leader exceeding the incoming
// maximum x contribute (their sum)/x, and the rest is the
// precomputed leader suffix. First/last partial blocks
// are scanned directly. Range assignment uses a per-block
// lazy flag (a uniform block is answered in O(1)).

int N, Q;
vector<long long> a;
int B, nb;
struct Block {
    int l, r;                    // inclusive, 0-based
    bool lazy = false;
    long long lazyVal = 0;
    vector<int> leaderPos;       // offsets within block
    vector<long long> leaderVal;
    vector<double> leaderSuf;    // walk sum from that leader to block end
    vector<long long> pref;      // prefix sums of a over the block (size len+1)
    long long sum = 0;
};
vector<Block> blocks;

void rebuild(Block& b) {
    int len = b.r - b.l + 1;
    b.pref.assign(len + 1, 0);
    for (int i = 0; i < len; i++) b.pref[i + 1] = b.pref[i] + a[b.l + i];
    b.sum = b.pref[len];
    b.leaderPos.clear();
    b.leaderVal.clear();
    long long mx = -1;
    for (int i = 0; i < len; i++) {
        if (a[b.l + i] > mx) {
            mx = a[b.l + i];
            b.leaderPos.push_back(i);
            b.leaderVal.push_back(mx);
        }
    }
    int m = b.leaderPos.size();
    b.leaderSuf.assign(m, 0.0);
    for (int k = m - 1; k >= 0; k--) {
        int start = b.leaderPos[k];
        int end = (k + 1 < m) ? b.leaderPos[k + 1] : len;
        // leader itself scores 1; the stretch after it up
        // to the next leader scores a_i / leaderVal
        double stretch = (double)(b.pref[end] - b.pref[start + 1]) / (double)b.leaderVal[k];
        b.leaderSuf[k] = 1.0 + stretch + (k + 1 < m ? b.leaderSuf[k + 1] : 0.0);
    }
}

void applyLazy(Block& b, long long v) {
    b.lazy = true;
    b.lazyVal = v;
    int len = b.r - b.l + 1;
    b.pref.assign(len + 1, 0);
    for (int i = 0; i < len; i++) b.pref[i + 1] = b.pref[i] + v;
    b.sum = v * len;
    b.leaderPos = {0};
    b.leaderVal = {v};
    b.leaderSuf = {(double)len};  // every element scores 1
}

void push(Block& b) {
    if (!b.lazy) return;
    for (int i = b.l; i <= b.r; i++) a[i] = b.lazyVal;
    b.lazy = false;
}

// walk contribution of a whole block given incoming max x;
// updates x to the max after the block
double blockWalk(Block& b, long long& x) {
    if (b.lazy) {
        int len = b.r - b.l + 1;
        double res;
        if (x == 0 || b.lazyVal > x) { res = (double)len; x = b.lazyVal; }
        else res = (double)(b.lazyVal * len) / (double)x;
        return res;
    }
    // first leader with value > x
    if (x == 0) {
        x = b.leaderVal.back();
        return b.leaderSuf[0];
    }
    int k = upper_bound(b.leaderVal.begin(), b.leaderVal.end(), x) - b.leaderVal.begin();
    double res;
    if (k == (int)b.leaderVal.size()) {
        res = (double)b.sum / (double)x;  // x >= 1 here for middle blocks
    } else {
        int pos = b.leaderPos[k];
        res = (double)b.pref[pos] / (double)x + b.leaderSuf[k];
        x = b.leaderVal.back();
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!(cin >> N >> Q)) return 0;
    a.resize(N);
    for (int i = 0; i < N; i++) cin >> a[i];
    B = 350;
    nb = (N + B - 1) / B;
    blocks.resize(nb);
    for (int i = 0; i < nb; i++) {
        blocks[i].l = i * B;
        blocks[i].r = min(N, (i + 1) * B) - 1;
        rebuild(blocks[i]);
    }
    cout.setf(ios::fixed);
    cout << setprecision(9);
    while (Q--) {
        int t;
        cin >> t;
        if (t == 1) {
            int l, r;
            cin >> l >> r;
            --l; --r;
            int bl = l / B, br = r / B;
            double ans = 0;
            long long x = 0;
            if (bl == br) {
                Block& b = blocks[bl];
                push(b);
                for (int i = l; i <= r; i++) {
                    x = max(x, a[i]);
                    ans += (double)a[i] / (double)x;
                }
            } else {
                // first partial block: direct scan
                {
                    Block& b = blocks[bl];
                    push(b);
                    for (int i = l; i <= b.r; i++) {
                        x = max(x, a[i]);
                        ans += (double)a[i] / (double)x;
                    }
                }
                for (int bi = bl + 1; bi <= br - 1; bi++) ans += blockWalk(blocks[bi], x);
                // last partial block: direct scan
                {
                    Block& b = blocks[br];
                    push(b);
                    for (int i = b.l; i <= r; i++) {
                        x = max(x, a[i]);
                        ans += (double)a[i] / (double)x;
                    }
                }
            }
            cout << ans / (r - l + 1) << "\n";
        } else if (t == 2) {
            int x, v;
            cin >> x >> v;
            --x;
            Block& b = blocks[x / B];
            push(b);
            a[x] = v;
            rebuild(b);
        } else {
            int l, r, v;
            cin >> l >> r >> v;
            --l; --r;
            int bl = l / B, br = r / B;
            if (bl == br) {
                Block& b = blocks[bl];
                push(b);
                for (int i = l; i <= r; i++) a[i] = v;
                rebuild(b);
            } else {
                {
                    Block& b = blocks[bl];
                    push(b);
                    for (int i = l; i <= b.r; i++) a[i] = v;
                    rebuild(b);
                }
                for (int bi = bl + 1; bi <= br - 1; bi++) applyLazy(blocks[bi], v);
                {
                    Block& b = blocks[br];
                    push(b);
                    for (int i = b.l; i <= r; i++) a[i] = v;
                    rebuild(b);
                }
            }
        }
    }
    return 0;
}
