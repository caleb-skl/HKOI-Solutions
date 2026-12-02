// M2505 Valentine Express
// A query asks: process the singles L..R (in boarding order)
// where each boarder cancels with a waiting single of the
// complementary type (B_x, A_x) if one is present, else
// waits.  Types split into independent complementary
// classes: for a pair {(a,b), (b,a)} with a != b, if beta is
// (#(a,b) waiting) - (#(b,a) waiting), every arrival moves
// beta by +-1 and exactly |beta| singles of the class are
// waiting (one side is always empty); for a self type (a,a)
// the waiting count is the parity of arrivals.  Boarding
// order inside a class is irrelevant (beta is a plain sum),
// so X does not matter: the answer for [L, R] is
//   sum over pair classes |signed count in [L,R]|
// + sum over self classes (count in [L,R] mod 2).
// Answered offline with Hilbert-order Mo's algorithm, O(1)
// per add/remove.
#include <bits/stdc++.h>
using namespace std;

// Hilbert order (standard)
inline long long hilbertOrder(int x, int y, int pw = 21, int rot = 0) {
    if (pw == 0) return 0;
    int h = 1 << (pw - 1);
    int seg = (x < h ? (y < h ? 0 : 3) : (y < h ? 1 : 2));
    seg = (seg + rot) & 3;
    const int rotateDelta[4] = {3, 0, 0, 1};
    int nx = x & (h - 1), ny = y & (h - 1);
    int nrot = (rot + rotateDelta[seg]) & 3;
    long long subSquareSize = 1LL << (2 * pw - 2);
    long long ans = seg * subSquareSize;
    long long add = hilbertOrder(nx, ny, pw - 1, nrot);
    ans += (seg == 1 || seg == 2) ? add : (subSquareSize - add - 1);
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, Q;
    long long M;
    if (!(cin >> N >> M >> Q)) return 0;
    vector<int> A(N + 1), B(N + 1);
    for (int i = 1; i <= N; i++) cin >> A[i];
    for (int i = 1; i <= N; i++) cin >> B[i];
    for (int i = 0; i < N; i++) { long long x; cin >> x; } // X: irrelevant
    // class id and sign per single
    vector<int> cls(N + 1), sgn(N + 1);
    vector<char> isSelf;
    unordered_map<long long, int> id;
    id.reserve(N * 2);
    int ncls = 0;
    for (int i = 1; i <= N; i++) {
        int a = A[i], b = B[i];
        int lo = min(a, b), hi = max(a, b);
        long long key = ((long long)lo << 32) | (unsigned)hi;
        auto it = id.find(key);
        int c;
        if (it == id.end()) {
            c = ncls++;
            id[key] = c;
            isSelf.push_back(a == b);
        } else c = it->second;
        cls[i] = c;
        sgn[i] = (a == lo) ? 1 : -1; // (lo,hi) counts +, (hi,lo) counts -
    }
    struct Query { int l, r, idx; long long ord; };
    vector<Query> qs(Q);
    for (int i = 0; i < Q; i++) {
        int L, R;
        cin >> L >> R;
        qs[i] = {L, R, i, hilbertOrder(L, R)};
    }
    sort(qs.begin(), qs.end(), [](const Query& u, const Query& v) { return u.ord < v.ord; });
    vector<int> bal(ncls, 0), par(ncls, 0);
    vector<long long> ans(Q);
    long long cur = 0;
    int curL = 1, curR = 0; // empty interval [1, 0]
    auto addPos = [&](int pos) {
        int c = cls[pos];
        if (isSelf[c]) {
            cur += par[c] ? -1 : 1;
            par[c] ^= 1;
        } else {
            int before = abs(bal[c]);
            bal[c] += sgn[pos];
            cur += abs(bal[c]) - before;
        }
    };
    auto removePos = [&](int pos) {
        int c = cls[pos];
        if (isSelf[c]) {
            cur += par[c] ? -1 : 1;
            par[c] ^= 1;
        } else {
            int before = abs(bal[c]);
            bal[c] -= sgn[pos];
            cur += abs(bal[c]) - before;
        }
    };
    for (auto& qu : qs) {
        while (curL > qu.l) { curL--; addPos(curL); }
        while (curR < qu.r) { curR++; addPos(curR); }
        while (curL < qu.l) { removePos(curL); curL++; }
        while (curR > qu.r) { removePos(curR); curR--; }
        ans[qu.idx] = cur;
    }
    for (int i = 0; i < Q; i++) cout << ans[i] << "\n";
    return 0;
}
