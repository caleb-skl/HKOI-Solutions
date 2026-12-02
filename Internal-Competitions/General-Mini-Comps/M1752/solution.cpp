// M1752 Money for Nothing
// Maximise (q_j - p_i) * (e_j - d_i) over producer/consumer
// pairs (only pairs with d_i < e_j and p_i < q_j can give a
// positive profit; the answer is floored at 0).
// Both sides are Pareto-pruned to monotone chains (producers:
// d increasing, p decreasing; consumers: e increasing, q
// increasing).  Along the producer chain the profit is NOT
// bitonic in general, so the per-consumer maximum is found by
// exact branch-and-bound over chain segments: for a segment
// [l, r], every profit in it is at most (q - p_r) * (e - d_l)
// (smallest p and smallest d in the segment), which is a valid
// upper bound; segments are refined best-first until the bound
// cannot beat the incumbent.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int m, n;
    if (!(cin >> m >> n)) return 0;
    vector<pair<long long, long long>> prod(m); // (d, p)
    for (int i = 0; i < m; i++) {
        long long p, d;
        cin >> p >> d;
        prod[i] = {d, p};
    }
    vector<pair<long long, long long>> cons(n); // (e, q)
    for (int j = 0; j < n; j++) {
        long long q, e;
        cin >> q >> e;
        cons[j] = {e, q};
    }
    // prune producers: sort by d asc (p asc on ties); keep strictly
    // decreasing p minima
    sort(prod.begin(), prod.end(), [](auto& x, auto& y) {
        if (x.first != y.first) return x.first < y.first;
        return x.second < y.second;
    });
    vector<long long> D, P;
    long long minP = LLONG_MAX;
    for (auto& pr : prod) {
        if (pr.second < minP) {
            minP = pr.second;
            D.push_back(pr.first);
            P.push_back(pr.second);
        }
    }
    int Pn = (int)D.size();
    // prune consumers: sort by e asc (q desc on ties); scan from
    // the largest e, keep strictly increasing q maxima
    sort(cons.begin(), cons.end(), [](auto& x, auto& y) {
        if (x.first != y.first) return x.first < y.first;
        return x.second > y.second;
    });
    vector<long long> E, Qv;
    long long maxQ = LLONG_MIN;
    for (int j = n - 1; j >= 0; j--) {
        if (cons[j].second > maxQ) {
            maxQ = cons[j].second;
            E.push_back(cons[j].first);
            Qv.push_back(cons[j].second);
        }
    }
    reverse(E.begin(), E.end());
    reverse(Qv.begin(), Qv.end());
    int Cn = (int)E.size();

    long long answer = 0;
    // branch and bound per consumer over producer index interval
    using Node = tuple<long long, int, int>; // (bound, l, r)
    vector<Node> heap;
    int warm = 0;
    for (int j = 0; j < Cn; j++) {
        long long e = E[j], q = Qv[j];
        // producers with d < e: indices [0, hiD]; with p < q:
        // indices [loP, Pn) since P is decreasing
        int hiD = (int)(lower_bound(D.begin(), D.end(), e) - D.begin()) - 1; // inclusive
        int lo = 0, hi = Pn;
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (P[mid] < q) hi = mid; else lo = mid + 1;
        }
        int loP = lo;
        int L = loP, R = hiD;
        if (L > R) continue;
        long long best = 0;
        auto evalAt = [&](int idx) {
            long long v = (q - P[idx]) * (e - D[idx]);
            if (v > best) best = v;
        };
        // warm starts: previous argmax (clamped) and interval ends
        int w = min(max(warm, L), R);
        evalAt(w);
        evalAt(L);
        evalAt(R);
        heap.clear();
        auto bound = [&](int l, int r) -> long long {
            __int128 b = (__int128)(q - P[r]) * (e - D[l]);
            return b > (__int128)4e18 ? (long long)4e18 : (long long)b;
        };
        heap.push_back({bound(L, R), L, R});
        push_heap(heap.begin(), heap.end());
        while (!heap.empty()) {
            pop_heap(heap.begin(), heap.end());
            auto [b, l, r] = heap.back();
            heap.pop_back();
            if (b <= best) break;
            if (l == r) {
                evalAt(l);
                continue;
            }
            int mid = (l + r) / 2;
            long long bl = bound(l, mid);
            if (bl > best) {
                heap.push_back({bl, l, mid});
                push_heap(heap.begin(), heap.end());
            }
            long long br = bound(mid + 1, r);
            if (br > best) {
                heap.push_back({br, mid + 1, r});
                push_heap(heap.begin(), heap.end());
            }
        }
        // remember argmax neighbourhood for the next warm start:
        // (cheap proxy: keep w where it was; evalAt already used it)
        warm = w;
        if (best > answer) answer = best;
    }
    cout << answer << "\n";
    return 0;
}
