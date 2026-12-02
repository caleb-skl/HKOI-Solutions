// M2402 Poem of Love
// Maximise occurrences of "LOVE" in a concatenation of all
// the words.  Occurrences are: internal to a word (fixed);
// crossing a join u|v in exactly three ways: u ends "L" and
// v starts "OVE"; u ends "LO" and v starts "VE"; u ends
// "LOV" and v starts "E"; or spanning three words as
// L|"OV"|E with the middle word exactly "OV".  Give each
// word a suffix class s in {0,1,2,3} (ends with none / "L"
// / "LO" / "LOV" -- a partition by last letter) and a
// prefix class p in {0,1,2,3} (starts with none / "E" /
// "VE" / "OVE").  A join gains iff (s,p) is (1,3), (2,2)
// or (3,1): three channels.  An "OV" word is an adapter
// between an s=1 word and a p=1 word (+1), competing with
// channel 1 for s=1 offers and channel 3 for p=1 needs.
// Gain edges form a partial pairing (one successor and one
// predecessor per word); a sequence realises exactly the
// acyclic pairings.  Word classes linked by a channel
// (successor/predecessor closure) form components; a cycle
// can only live inside one component and is forced iff the
// component's pairing saturates it, so a component with
// channel gain G and W words contributes min(G, W - 1).
// Adapters consume one s=1 offer and one p=1 need each;
// the number t of adapters is enumerated over split
// breakpoints and the diverted offers/needs are split
// greedily between components.  First/last word types are
// enumerated (their need/offer go unused).
#include <bits/stdc++.h>
using namespace std;

int suffixClass(const string& w) {
    int n = (int)w.size();
    if (n >= 3 && w.compare(n - 3, 3, "LOV") == 0) return 3;
    if (n >= 2 && w.compare(n - 2, 2, "LO") == 0) return 2;
    if (n >= 1 && w.back() == 'L') return 1;
    return 0;
}
int prefixClass(const string& w) {
    if (w.rfind("OVE", 0) == 0) return 3;
    if (w.rfind("VE", 0) == 0) return 2;
    if (!w.empty() && w[0] == 'E') return 1;
    return 0;
}
int internalCount(const string& w) {
    int c = 0;
    for (size_t i = 0; i + 4 <= w.size(); i++)
        if (w.compare(i, 4, "LOVE") == 0) c++;
    return c;
}

struct DSU {
    vector<int> p;
    DSU(int n = 0) { init(n); }
    void init(int n) { p.resize(n); iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    void unite(int a, int b) { p[find(a)] = find(b); }
};

struct Comp {
    long long o1 = 0, o3 = 0, n1 = 0, n3 = 0, o2 = 0, n2 = 0, words = 0;
    long long c2() const { return min(o2, n2); }
    long long B0() const { return min(o3, n1); }
    long long A0() const { return min(o1, n3); }
    long long gain() const { return A0() + B0() + c2(); }
    long long net() const { return min(gain(), words - 1); }
    long long netD(long long d) const { // d offers diverted
        return min(min(o1 - d, n3) + B0() + c2(), words - 1);
    }
    long long netE(long long e) const { // e needs diverted
        return min(A0() + min(o3, n1 - e) + c2(), words - 1);
    }
    long long netDE(long long d, long long e) const {
        return min(min(o1 - d, n3) + min(o3, n1 - e) + c2(), words - 1);
    }
};

// Items whose net is a concave piecewise-linear function of the
// diversion d in [0, D] with marginal losses 0/1 between the
// given breakpoints.  greedySplit maximises the sum of nets
// subject to the diversions summing to exactly T (infeasible
// -> NEG).  prefixSums returns the kink totals of the optimal
// split (prefix sums of segment lengths in loss order).
struct SplitItem {
    long long D = 0;
    vector<long long> bp;
    function<long long(long long)> net;
};
const long long NEG = LLONG_MIN / 4;
struct Seg { long long lossPer, len; int idx; long long start; };
vector<Seg> buildSegs(vector<SplitItem>& items) {
    vector<Seg> segs;
    for (int i = 0; i < (int)items.size(); i++) {
        auto& b = items[i].bp;
        for (size_t k = 0; k + 1 < b.size(); k++) {
            long long a = b[k], c = b[k + 1];
            if (c <= a) continue;
            long long loss = items[i].net(a) - items[i].net(c);
            segs.push_back({loss / (c - a), c - a, i, a});
        }
    }
    sort(segs.begin(), segs.end(), [](const Seg& u, const Seg& v) {
        if (u.lossPer != v.lossPer) return u.lossPer < v.lossPer;
        if (u.idx != v.idx) return u.idx < v.idx;
        return u.start < v.start;
    });
    return segs;
}
long long greedySplit(vector<SplitItem>& items, long long T) {
    if (items.empty()) return T == 0 ? 0 : NEG;
    long long totalD = 0;
    for (auto& it : items) totalD += it.D;
    if (T > totalD) return NEG;
    auto segs = buildSegs(items);
    vector<long long> alloc(items.size(), 0);
    long long remain = T;
    for (auto& s : segs) {
        if (remain == 0) break;
        long long take = min(s.len, remain);
        alloc[s.idx] = s.start + take; // prefix property holds (loss order)
        remain -= take;
    }
    if (remain != 0) return NEG;
    long long sum = 0;
    for (int i = 0; i < (int)items.size(); i++) sum += items[i].net(alloc[i]);
    return sum;
}
vector<long long> splitKinks(vector<SplitItem>& items) {
    vector<long long> out = {0};
    if (items.empty()) return out;
    auto segs = buildSegs(items);
    long long acc = 0;
    for (auto& s : segs) { acc += s.len; out.push_back(acc); }
    return out;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    struct Word { int s, p; bool ov; };
    vector<Word> ws(N);
    long long internal = 0;
    for (int i = 0; i < N; i++) {
        string w;
        cin >> w;
        ws[i] = {suffixClass(w), prefixClass(w), w == "OV"};
        internal += internalCount(w);
    }
    if (N == 1) { cout << internal << "\n"; return 0; }
    struct Type { int s, p; bool ov; int cnt; };
    vector<Type> types;
    {
        map<tuple<int, int, bool>, int> mp;
        for (auto& w : ws) {
            if (w.s == 0 && w.p == 0 && !w.ov) continue;
            mp[{w.s, w.p, w.ov}]++;
        }
        for (auto& [k, c] : mp) types.push_back({get<0>(k), get<1>(k), get<2>(k), c});
    }
    int T = types.size();
    DSU dsu(T);
    for (int i = 0; i < T; i++) {
        int target = (types[i].s == 1) ? 3 : (types[i].s == 2) ? 2 : (types[i].s == 3) ? 1 : -1;
        if (target < 0) continue;
        for (int j = 0; j < T; j++)
            if (types[j].p == target) dsu.unite(i, j);
    }
    struct FL { int s, p; bool ov; int cnt; bool inert; };
    vector<FL> fltypes;
    for (auto& t : types) fltypes.push_back({t.s, t.p, t.ov, t.cnt, false});
    {
        int inertCnt = 0;
        for (auto& w : ws) if (w.s == 0 && w.p == 0 && !w.ov) inertCnt++;
        if (inertCnt) fltypes.push_back({0, 0, false, inertCnt, true});
    }
    auto makeItemO = [](const Comp& C) {
        SplitItem it;
        it.D = C.o1;
        vector<long long> b = {0, C.o1, max(0LL, C.o1 - C.n3)};
        long long need = (C.words - 1) - C.B0() - C.c2();
        if (need >= 0 && need <= C.n3 && need <= C.o1) b.push_back(C.o1 - need);
        sort(b.begin(), b.end());
        b.erase(unique(b.begin(), b.end()), b.end());
        it.bp = b;
        it.net = [&C](long long d) { return C.netD(d); };
        return it;
    };
    auto makeItemN = [](const Comp& C) {
        SplitItem it;
        it.D = C.n1;
        vector<long long> b = {0, C.n1, max(0LL, C.n1 - C.o3)};
        long long need = (C.words - 1) - C.A0() - C.c2();
        if (need >= 0 && need <= C.o3 && need <= C.n1) b.push_back(C.n1 - need);
        sort(b.begin(), b.end());
        b.erase(unique(b.begin(), b.end()), b.end());
        it.bp = b;
        it.net = [&C](long long e) { return C.netE(e); };
        return it;
    };
    long long answer = internal;
    int F = fltypes.size();
    for (int fi = 0; fi < F; fi++) {
        for (int li = 0; li < F; li++) {
            if (fi == li && fltypes[fi].cnt < 2) continue;
            map<int, Comp> compMap;
            long long ovAvail = 0;
            for (int i = 0; i < T; i++) {
                if (types[i].ov) {
                    ovAvail += types[i].cnt;
                    if (fltypes[fi].ov) ovAvail -= 1;
                    if (fltypes[li].ov) ovAvail -= 1;
                    continue;
                }
                Comp& C = compMap[dsu.find(i)];
                long long c = types[i].cnt;
                C.words += c;
                if (types[i].s == 1) C.o1 += c;
                if (types[i].s == 2) C.o2 += c;
                if (types[i].s == 3) C.o3 += c;
                if (types[i].p == 1) C.n1 += c;
                if (types[i].p == 2) C.n2 += c;
                if (types[i].p == 3) C.n3 += c;
                if (!fltypes[li].inert && !fltypes[li].ov && fltypes[li].s == types[i].s && fltypes[li].p == types[i].p) {
                    if (types[i].s == 1) C.o1--;
                    if (types[i].s == 2) C.o2--;
                    if (types[i].s == 3) C.o3--;
                }
                if (!fltypes[fi].inert && !fltypes[fi].ov && fltypes[fi].s == types[i].s && fltypes[fi].p == types[i].p) {
                    if (types[i].p == 1) C.n1--;
                    if (types[i].p == 2) C.n2--;
                    if (types[i].p == 3) C.n3--;
                }
            }
            vector<Comp> comps;
            for (auto& [k, C] : compMap) comps.push_back(C);
            long long baseConst = 0, totO1 = 0, totN1 = 0;
            vector<int> pureO, pureN, both;
            for (int i = 0; i < (int)comps.size(); i++) {
                totO1 += comps[i].o1;
                totN1 += comps[i].n1;
                bool ho = comps[i].o1 > 0, hn = comps[i].n1 > 0;
                if (ho && hn) both.push_back(i);
                else if (ho) pureO.push_back(i);
                else if (hn) pureN.push_back(i);
                else baseConst += comps[i].net();
            }
            long long tMax = min({ovAvail, totO1, totN1});
            long long bestBoundary = NEG;
            function<void(int, long long, long long, long long)> rec =
                [&](int bi, long long dUsed, long long eUsed, long long bothNet) {
                    if (bi == (int)both.size()) {
                        vector<SplitItem> itemsO, itemsN;
                        for (int i : pureO) itemsO.push_back(makeItemO(comps[i]));
                        for (int i : pureN) itemsN.push_back(makeItemN(comps[i]));
                        vector<long long> cand = {tMax};
                        for (long long k : splitKinks(itemsO)) cand.push_back(dUsed + k);
                        for (long long k : splitKinks(itemsN)) cand.push_back(eUsed + k);
                        cand.push_back(dUsed);
                        cand.push_back(eUsed);
                        sort(cand.begin(), cand.end());
                        cand.erase(unique(cand.begin(), cand.end()), cand.end());
                        for (long long t : cand) {
                            if (t < 0 || t > tMax || t < dUsed || t < eUsed) continue;
                            long long so = greedySplit(itemsO, t - dUsed);
                            if (so == NEG) continue;
                            long long sn = greedySplit(itemsN, t - eUsed);
                            if (sn == NEG) continue;
                            bestBoundary = max(bestBoundary, baseConst + bothNet + so + sn + t);
                        }
                        return;
                    }
                    const Comp& C = comps[both[bi]];
                    vector<long long> ds = {0, C.o1, max(0LL, C.o1 - C.n3)};
                    vector<long long> es = {0, C.n1, max(0LL, C.n1 - C.o3)};
                    sort(ds.begin(), ds.end()); ds.erase(unique(ds.begin(), ds.end()), ds.end());
                    sort(es.begin(), es.end()); es.erase(unique(es.begin(), es.end()), es.end());
                    for (long long d : ds)
                        for (long long e : es)
                            rec(bi + 1, dUsed + d, eUsed + e, bothNet + C.netDE(d, e));
                };
            rec(0, 0, 0, 0);
            if (bestBoundary != NEG) answer = max(answer, internal + bestBoundary);
        }
    }
    cout << answer << "\n";
    return 0;
}
