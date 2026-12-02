#include <vector>
#include <algorithm>
#include <numeric>
using namespace std;

// T223 Skills
// Maximise the number of skills learned with budget S. Learning skill i
// costs A_i, or B_i if some previously learned skill has a strictly higher
// level. For any fixed SET of skills, ordering them by decreasing level is
// optimal: skills at the set's maximum level pay A (nothing higher exists
// to discount them), every lower skill pays B. So a set whose maximum level
// is v costs (sum of A over chosen level-v skills) + (sum of B over chosen
// lower skills). For fixed v the cheapest choices are independent: the
// j cheapest A in group v and the c cheapest B among all lower levels.
// Iterate v over distinct levels in increasing order, maintaining the
// lower levels' B values in a Fenwick tree (counts + sums over compressed
// B) that yields "sum of c smallest B" and its inverse in O(log N).

struct Fenwick {
    int n;
    vector<long long> cnt, sum;
    Fenwick(int n = 0) { init(n); }
    void init(int n_) { n = n_; cnt.assign(n + 1, 0); sum.assign(n + 1, 0); }
    void add(int idx, long long dc, long long ds) {
        for (int i = idx + 1; i <= n; i += i & -i) { cnt[i] += dc; sum[i] += ds; }
    }
    // largest c such that the sum of the c smallest inserted values <= budget;
    // also returns that sum.
    pair<long long, long long> maxTake(long long budget, const vector<int>& vals) const {
        // binary lifting on counts with sums
        int idx = 0;
        long long takenCnt = 0, takenSum = 0;
        int pw = 1;
        while ((pw << 1) <= n) pw <<= 1;
        for (int step = pw; step; step >>= 1) {
            int nxt = idx + step;
            if (nxt <= n) {
                long long c = cnt[nxt], s = sum[nxt];
                if (takenSum + s <= budget) { idx = nxt; takenCnt += c; takenSum += s; }
            }
        }
        // idx = largest BIT prefix fully affordable; try to extend within the
        // next bucket (position idx, 0-based value index idx).
        if (idx < n) {
            // count of value vals[idx] currently inserted:
            // query point count via a prefix difference using cnt tree sums.
            // Simpler: we track point counts externally is not available;
            // use fenwick point query:
            auto pointCnt = [&](int p) {
                long long res = 0;
                // prefix(p) - prefix(p-1) on the cnt tree
                auto pref = [&](int pp) {
                    long long r = 0;
                    for (int i = pp + 1; i > 0; i -= i & -i) r += cnt[i];
                    return r;
                };
                return pref(p) - (p ? pref(p - 1) : 0);
            };
            long long have = pointCnt(idx);
            long long v = vals[idx];
            if (v > 0) {
                long long can = (budget - takenSum) / v;
                if (can > have) can = have;
                takenCnt += can;
                takenSum += can * v;
            }
        }
        return {takenCnt, takenSum};
    }
};

int skill(int N, long long S, vector<int> L, vector<int> A, vector<int> B) {
    struct Sk { int l, a, b; };
    vector<Sk> sk(N);
    for (int i = 0; i < N; i++) sk[i] = {L[i], A[i], B[i]};
    sort(sk.begin(), sk.end(), [](const Sk& x, const Sk& y) { return x.l < y.l; });

    // compress B values
    vector<int> vals(N);
    for (int i = 0; i < N; i++) vals[i] = sk[i].b;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    auto bIdx = [&](int b) { return (int)(lower_bound(vals.begin(), vals.end(), b) - vals.begin()); };

    Fenwick fw((int)vals.size());
    int answer = 0;
    int i = 0;
    vector<int> groupA;
    while (i < N) {
        int j = i;
        while (j < N && sk[j].l == sk[i].l) j++;
        // group [i, j) is the candidate maximum level
        groupA.clear();
        for (int t = i; t < j; t++) groupA.push_back(sk[t].a);
        sort(groupA.begin(), groupA.end());
        long long pref = 0;
        for (int take = 1; take <= (int)groupA.size(); take++) {
            pref += groupA[take - 1];
            if (pref > S) break;
            auto res = fw.maxTake(S - pref, vals);
            answer = max(answer, take + (int)res.first);
        }
        // now this group joins the lower pool
        for (int t = i; t < j; t++) fw.add(bIdx(sk[t].b), 1, sk[t].b);
        i = j;
    }
    return answer;
}
