// M1761 OI Contest
// Average rank of every participant over the contest [0, T).
// Totals only ever increase (per-problem scores are maxima).
// Participants are kept in a treap keyed by (total, id) with
// subtree-uniform lazy tags (rank add V, time advance Dt,
// cross term C): a tag means "every rank in the subtree first
// accumulated its old adds, then time passed".  Composing a
// new tag (V2, T2, C2) after a stored one (V1, T1, C1) gives
// C = C1 + C2 + V1 * T2, which makes a global time advance an
// O(1) root operation.  When participant X improves s -> s':
// extract X, add +1 to the ranks of all participants with
// totals in [s, s') (X has just passed them), set X's rank to
// 1 + #{totals > s'}, and reinsert X.  Each node's accumulated
// rank-time integral is kept in __int128.
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 500000 + 5;
long long ntot[MAXN], nid[MAXN];
int npr[MAXN], nlc[MAXN], nrc[MAXN], ncnt[MAXN];
long long nmn[MAXN], nmx[MAXN];
long long rankValArr[MAXN], rankSumArr[MAXN];
__int128 intSumArr[MAXN];
long long tagVArr[MAXN], tagTArr[MAXN];
__int128 tagCArr[MAXN];
int nodeCnt = 0;

inline int getCnt(int x) { return x ? ncnt[x] : 0; }
inline long long getRankSum(int x) { return x ? rankSumArr[x] : 0; }

void upd(int x) {
    if (!x) return;
    ncnt[x] = 1 + getCnt(nlc[x]) + getCnt(nrc[x]);
    rankSumArr[x] = rankValArr[x] + getRankSum(nlc[x]) + getRankSum(nrc[x]);
    nmn[x] = nlc[x] ? nmn[nlc[x]] : ntot[x];
    nmx[x] = nrc[x] ? nmx[nrc[x]] : ntot[x];
}

// apply operation (V, T, C) to the whole subtree of x
void applyNode(int x, long long V, long long T, __int128 C) {
    if (!x) return;
    intSumArr[x] += (__int128)rankValArr[x] * T + C;
    rankValArr[x] += V;
    rankSumArr[x] += V * (long long)ncnt[x];
    tagCArr[x] += C + (__int128)tagVArr[x] * T;
    tagVArr[x] += V;
    tagTArr[x] += T;
}

void push(int x) {
    if (!x) return;
    if (tagVArr[x] || tagTArr[x] || tagCArr[x] != 0) {
        applyNode(nlc[x], tagVArr[x], tagTArr[x], tagCArr[x]);
        applyNode(nrc[x], tagVArr[x], tagTArr[x], tagCArr[x]);
        tagVArr[x] = 0;
        tagTArr[x] = 0;
        tagCArr[x] = 0;
    }
}

// split by key < (kTot, kId) -> l, >= -> r
void split(int x, long long kTot, long long kId, int& l, int& r) {
    if (!x) { l = r = 0; return; }
    push(x);
    if (ntot[x] < kTot || (ntot[x] == kTot && nid[x] < kId)) {
        split(nrc[x], kTot, kId, nrc[x], r);
        l = x;
        upd(l);
    } else {
        split(nlc[x], kTot, kId, l, nlc[x]);
        r = x;
        upd(r);
    }
}

int mergeTreap(int a, int b) {
    if (!a) return b;
    if (!b) return a;
    if (npr[a] < npr[b]) {
        push(a);
        nrc[a] = mergeTreap(nrc[a], b);
        upd(a);
        return a;
    }
    push(b);
    nlc[b] = mergeTreap(a, nlc[b]);
    upd(b);
    return b;
}

// add v to ranks of all nodes with total in [lo, hi)
void rangeAdd(int x, long long lo, long long hi, long long v) {
    if (!x || v == 0) return;
    if (nmx[x] < lo || nmn[x] >= hi) return;
    if (nmn[x] >= lo && nmx[x] < hi) {
        applyNode(x, v, 0, 0);
        return;
    }
    push(x);
    if (ntot[x] >= lo && ntot[x] < hi) rankValArr[x] += v;
    rangeAdd(nlc[x], lo, hi, v);
    rangeAdd(nrc[x], lo, hi, v);
    upd(x);
}

long long countGreater(int x, long long s) {
    if (!x) return 0;
    if (nmn[x] > s) return ncnt[x];
    if (nmx[x] <= s) return 0;
    long long res = (ntot[x] > s) ? 1 : 0;
    res += countGreater(nlc[x], s);
    res += countGreater(nrc[x], s);
    return res;
}

// erase the node with key (kTot, kId); returns the new root and
// the erased node's index (its tag has been pushed and cleared)
int eraseKey(int x, long long kTot, long long kId, int& erased) {
    push(x);
    if (ntot[x] == kTot && nid[x] == kId) {
        erased = x;
        return mergeTreap(nlc[x], nrc[x]);
    }
    if (kTot < ntot[x] || (kTot == ntot[x] && kId < nid[x]))
        nlc[x] = eraseKey(nlc[x], kTot, kId, erased);
    else
        nrc[x] = eraseKey(nrc[x], kTot, kId, erased);
    upd(x);
    return x;
}

int insertNode(int x, int node) {
    if (!x) {
        upd(node);
        return node;
    }
    if (npr[node] < npr[x]) {
        split(x, ntot[node], nid[node], nlc[node], nrc[node]);
        upd(node);
        return node;
    }
    push(x);
    if (ntot[node] < ntot[x] || (ntot[node] == ntot[x] && nid[node] < nid[x]))
        nlc[x] = insertNode(nlc[x], node);
    else
        nrc[x] = insertNode(nrc[x], node);
    upd(x);
    return x;
}

void collect(int x, vector<__int128>& ans) {
    if (!x) return;
    push(x);
    collect(nlc[x], ans);
    ans[nid[x]] = intSumArr[x];
    collect(nrc[x], ans);
}

struct Sub {
    long long a;
    int b, c, d;
};

int main() {
    if (!freopen("contest.in", "r", stdin)) return 0;
    freopen("contest.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, K;
    long long M, T;
    if (!(cin >> N >> M >> K >> T)) return 0;
    vector<Sub> subs(K);
    for (int i = 0; i < K; i++) cin >> subs[i].a >> subs[i].b >> subs[i].c >> subs[i].d;
    sort(subs.begin(), subs.end(), [](const Sub& x, const Sub& y) { return x.a < y.a; });

    mt19937_64 rng(1234567);
    int root = 0;
    vector<long long> total(N + 1, 0);
    vector<int> nodeOf(N + 1, 0);
    for (int i = 1; i <= N; i++) {
        int x = ++nodeCnt;
        ntot[x] = 0; nid[x] = i;
        npr[x] = (int)rng();
        nlc[x] = nrc[x] = 0;
        ncnt[x] = 1;
        nmn[x] = nmx[x] = 0;
        rankValArr[x] = 1;
        rankSumArr[x] = 1;
        intSumArr[x] = 0;
        tagVArr[x] = tagTArr[x] = 0;
        tagCArr[x] = 0;
        nodeOf[i] = x;
        root = mergeTreap(root, x);
    }

    unordered_map<long long, int> best;
    best.reserve(K * 2 + 10);
    long long curT = 0;
    int i = 0;
    while (i < K) {
        long long t = subs[i].a;
        if (t > curT) {
            applyNode(root, 0, t - curT, 0);
            curT = t;
        }
        int j = i;
        while (j < K && subs[j].a == t) {
            const Sub& sb = subs[j];
            long long key = ((long long)sb.b << 32) | (unsigned int)sb.c;
            auto it = best.find(key);
            int cur = (it == best.end() ? 0 : it->second);
            if (sb.d > cur) {
                best[key] = sb.d;
                long long s = total[sb.b];
                long long sp = s + (sb.d - cur);
                total[sb.b] = sp;
                int node = nodeOf[sb.b];
                // extract the participant's node
                int erased = 0;
                root = eraseKey(root, s, sb.b, erased);
                // participants with totals in [s, sp) gain one rank
                rangeAdd(root, s, sp, 1);
                long long newRank = 1 + countGreater(root, sp);
                // the erased node's tag was pushed during erase;
                // detach it and set its new key and rank
                nlc[node] = nrc[node] = 0;
                tagVArr[node] = 0;
                tagTArr[node] = 0;
                tagCArr[node] = 0;
                ntot[node] = sp;
                rankValArr[node] = newRank;
                upd(node);
                root = insertNode(root, node);
            }
            j++;
        }
        i = j;
    }
    if (T > curT) applyNode(root, 0, T - curT, 0);

    vector<__int128> ans(N + 1, 0);
    collect(root, ans);
    cout.setf(ios::fixed);
    cout << setprecision(12);
    for (int p = 1; p <= N; p++) {
        long long v = (long long)ans[p]; // <= N * T <= 5e14, exact
        cout << (double)v / (double)T + 1e-18 << "\n";
    }
    return 0;
}
