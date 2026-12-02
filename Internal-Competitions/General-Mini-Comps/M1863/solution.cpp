// M1863 Osu!
// Maintain the minimum of S_j * S_k + T_j + T_k over all plan pairs
// (j from part A, k from part B).  Every pair is completed at the
// moment its later plan is inserted, so keep a running minimum: when
// a plan (S, T) is added to one side, the best partner on the other
// side minimises S_other * S + T_other -- a minimum of lines
// (slope S_other, intercept T_other) at x = S.  Two Li Chao trees
// over the compressed S coordinates give O(log N) per operation.
#include <bits/stdc++.h>
using namespace std;

struct Line {
    long long m = 0;          // slope
    long long b = (long long)4e18; // intercept
    long long at(long long x) const {
        return (long long)((__int128)m * x + b);
    }
};

struct LiChao {
    int n;
    vector<long long> xs;
    vector<Line> tree;
    LiChao() {}
    LiChao(const vector<long long>& coords) { init(coords); }
    void init(const vector<long long>& coords) {
        xs = coords;
        n = (int)xs.size();
        tree.assign(4 * max(1, n), Line());
    }
    void addLine(Line nw) { addLine(1, 0, n - 1, nw); }
    void addLine(int node, int l, int r, Line nw) {
        int mid = (l + r) / 2;
        Line cur = tree[node];
        long long xl = xs[l], xm = xs[mid], xr = xs[r];
        if (nw.at(xm) < cur.at(xm)) swap(nw, cur), tree[node] = cur;
        else tree[node] = cur;
        if (l == r) return;
        if (nw.at(xl) < tree[node].at(xl)) addLine(node * 2, l, mid, nw);
        else if (nw.at(xr) < tree[node].at(xr)) addLine(node * 2 + 1, mid + 1, r, nw);
    }
    long long query(long long x) const {
        int idx = lower_bound(xs.begin(), xs.end(), x) - xs.begin();
        return query(1, 0, n - 1, idx, x);
    }
    long long query(int node, int l, int r, int idx, long long x) const {
        long long res = tree[node].at(x);
        if (l == r) return res;
        int mid = (l + r) / 2;
        if (idx <= mid) return min(res, query(node * 2, l, mid, idx, x));
        return min(res, query(node * 2 + 1, mid + 1, r, idx, x));
    }
};

struct Op {
    int type;
    int side; // 0 = A, 1 = B
    long long S, T;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    long long A0, B0;
    if (!(cin >> N >> A0 >> B0)) return 0;
    vector<Op> ops;
    ops.reserve(N);
    vector<long long> allS;
    allS.push_back(A0);
    allS.push_back(B0);
    for (int i = 0; i < N; i++) {
        int t;
        cin >> t;
        if (t == 1) {
            char c;
            long long S, T;
            cin >> c >> S >> T;
            ops.push_back({1, c == 'B' ? 1 : 0, S, T});
            allS.push_back(S);
        } else {
            ops.push_back({2, 0, 0, 0});
        }
    }
    sort(allS.begin(), allS.end());
    allS.erase(unique(allS.begin(), allS.end()), allS.end());
    LiChao lichaoA(allS), lichaoB(allS); // lines of plans of that side
    lichaoA.addLine({A0, 0});
    lichaoB.addLine({B0, 0});
    long long answer = (long long)((__int128)A0 * B0);
    string out;
    for (const Op& op : ops) {
        if (op.type == 1) {
            if (op.side == 0) { // new A plan: query B lines at S
                long long cand = lichaoB.query(op.S) + op.T;
                answer = min(answer, cand);
                lichaoA.addLine({op.S, op.T});
            } else { // new B plan: query A lines at S
                long long cand = lichaoA.query(op.S) + op.T;
                answer = min(answer, cand);
                lichaoB.addLine({op.S, op.T});
            }
        } else {
            out += to_string(answer);
            out += '\n';
        }
    }
    cout << out;
    return 0;
}
