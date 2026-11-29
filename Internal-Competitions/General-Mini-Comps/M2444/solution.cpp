#include <bits/stdc++.h>
using namespace std;

// M2444 Jumping Challenge. For a challenge (L, R, K) we may raise
// columns L..R-1 (the destination column R keeps its height: the
// samples force this reading — in sample challenge 3, raising
// column 5 as well would give 4, but the printed answer is 5) by a
// total of at most K blocks, minimising the sum of |height
// differences| along the range. Raising a maximal constant segment
// uniformly changes only its two boundary edges; its gain rate is
// (# higher neighbours) - (# lower neighbours), which is positive
// only for a segment whose neighbours are all higher (or which has
// a single higher neighbour at the range edge). Always raising a
// maximum-rate segment to its lower higher neighbour (merging) is
// optimal — a water-filling argument — and produces a gain
// schedule: a list of (cost, gain) phases with at most one phase
// per merge. Each distinct (L, R) range is simulated once with an
// unlimited budget; every query with that range is then answered
// from the schedule by binary search.

struct Event {
    long long cumCost; // cost before this event
    long long cumGain; // gain before this event
    long long width;
    long long rate;
    long long delta;   // height raised in this event
};

struct Schedule {
    long long E0 = 0;
    vector<Event> ev; // in order
    long long totalCost = 0, totalGain = 0;
    long long answer(long long K) const {
        if (ev.empty() || K == 0) return E0;
        // binary search last event with cumCost + width*delta <= K ... use cumCost of next
        int lo = 0, hi = (int)ev.size();
        // find first event whose full cost exceeds K
        vector<long long> dummy;
        int l = 0, r = (int)ev.size();
        while (l < r) {
            int mid = (l + r) / 2;
            long long full = ev[mid].cumCost + ev[mid].width * ev[mid].delta;
            if (full <= K) l = mid + 1; else r = mid;
        }
        int idx = l; // events [0, idx) fully applied
        long long gain = 0;
        long long spent = 0;
        if (idx > 0) {
            gain = ev[idx - 1].cumGain + ev[idx - 1].rate * ev[idx - 1].delta;
            spent = ev[idx - 1].cumCost + ev[idx - 1].width * ev[idx - 1].delta;
        }
        if (idx < (int)ev.size()) {
            long long rem = K - spent;
            long long d = min(ev[idx].delta, rem / ev[idx].width);
            gain += ev[idx].rate * d;
        }
        return E0 - gain;
    }
};

Schedule buildSchedule(const vector<long long> &A, int L, int R) {
    // A 0-indexed; range [L, R] inclusive; column R fixed
    int n = R - L + 1;
    Schedule sch;
    long long E0 = 0;
    for (int i = L; i < R; i++) E0 += llabs(A[i] - A[i + 1]);
    sch.E0 = E0;
    struct Seg { int l, r; long long h; int lf, rt; bool alive = true; bool fixed = false; };
    vector<Seg> segs;
    for (int i = L; i <= R; ) {
        int j = i;
        while (j + 1 <= R && A[j + 1] == A[i]) j++;
        Seg s; s.l = i; s.r = j; s.h = A[i];
        s.lf = segs.empty() ? -1 : (int)segs.size() - 1;
        s.rt = -1;
        s.fixed = (j == R);
        if (!segs.empty()) segs.back().rt = (int)segs.size();
        segs.push_back(s);
        i = j + 1;
    }
    auto rate = [&](int s) -> long long {
        long long v = 0;
        int lf = segs[s].lf, rt = segs[s].rt;
        if (lf >= 0) v += (segs[lf].h > segs[s].h) ? 1 : -1;
        if (rt >= 0) v += (segs[rt].h > segs[s].h) ? 1 : -1;
        return v;
    };
    using pli = pair<long long,int>;
    priority_queue<pli> pq; // max-heap by rate
    vector<long long> ver(segs.size(), 0);
    for (int s = 0; s < (int)segs.size(); s++)
        if (!segs[s].fixed && rate(s) > 0) pq.push({rate(s), s});
    long long cumCost = 0, cumGain = 0;
    vector<char> inheap(segs.size(), 0);
    while (!pq.empty()) {
        auto [rt_, s] = pq.top(); pq.pop();
        if (!segs[s].alive || segs[s].fixed) continue;
        long long cur = rate(s);
        if (cur <= 0 || cur != rt_) continue;
        int lf = segs[s].lf, rtx = segs[s].rt;
        long long target = LLONG_MAX;
        if (lf >= 0) target = min(target, segs[lf].h);
        if (rtx >= 0) target = min(target, segs[rtx].h);
        long long delta = target - segs[s].h;
        long long width = segs[s].r - segs[s].l + 1;
        Event ev; ev.cumCost = cumCost; ev.cumGain = cumGain; ev.width = width; ev.rate = cur; ev.delta = delta;
        sch.ev.push_back(ev);
        cumCost += width * delta;
        cumGain += cur * delta;
        segs[s].h += delta;
        // merge with neighbours at the same height
        int nl = segs[s].l, nr = segs[s].r, nlf = lf, nrt = rtx;
        bool fixed = false;
        if (lf >= 0 && segs[lf].h == target) {
            segs[lf].alive = false; nl = segs[lf].l; nlf = segs[lf].lf;
            if (segs[lf].fixed) fixed = true;
        }
        if (rtx >= 0 && segs[rtx].h == target) {
            segs[rtx].alive = false; nr = segs[rtx].r; nrt = segs[rtx].rt;
            if (segs[rtx].fixed) fixed = true;
        }
        segs[s].l = nl; segs[s].r = nr; segs[s].lf = nlf; segs[s].rt = nrt; segs[s].fixed = fixed;
        if (nlf >= 0) segs[nlf].rt = s;
        if (nrt >= 0) segs[nrt].lf = s;
        if (!fixed && rate(s) > 0) pq.push({rate(s), s});
        if (nlf >= 0 && !segs[nlf].fixed && rate(nlf) > 0) pq.push({rate(nlf), nlf});
        if (nrt >= 0 && !segs[nrt].fixed && rate(nrt) > 0) pq.push({rate(nrt), nrt});
    }
    sch.totalCost = cumCost; sch.totalGain = cumGain;
    return sch;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ifstream in("challenge.in");
    ofstream out("challenge.out");
    istream &is = in.good() ? (istream &)in : (istream &)cin;
    ostream &os = in.good() ? (ostream &)out : (ostream &)cout;
    int N, Q;
    if (!(is >> N >> Q)) return 0;
    vector<long long> A(N);
    for (int i = 0; i < N; i++) is >> A[i];
    struct Query { int L, R; long long K; int idx; };
    vector<Query> queries(Q);
    map<pair<int,int>, vector<int>> byRange;
    for (int i = 0; i < Q; i++) {
        int L, R; long long K;
        is >> L >> R >> K; --L; --R;
        queries[i] = {L, R, K, i};
        byRange[{L, R}].push_back(i);
    }
    vector<long long> ans(Q);
    for (auto &kv : byRange) {
        Schedule sch = buildSchedule(A, kv.first.first, kv.first.second);
        for (int qi : kv.second) ans[qi] = sch.answer(queries[qi].K);
    }
    for (int i = 0; i < Q; i++) os << ans[i] << "\n";
    return 0;
}
