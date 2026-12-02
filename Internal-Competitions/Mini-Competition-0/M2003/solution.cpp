// M2003 Corona and Masks
// A pharmacy first visited at time t yields max(0, A - t);
// the global clock runs through travel, returns and both
// trips.  Two trips in the same direction are dominated by
// one trip to the farther reach, so the trips go to
// opposite sides.  The second trip should run to the far
// end of its side (extending it can only add), so with
// G_side(t) = total stock of a side at time t (computable
// from the sorted values A_i - dist_i by binary search),
// the answer is max over first-trip reaches k of
// Y_side1(k, 0) + G_side2(2 * reach_k), in both orders.
#include <bits/stdc++.h>
using namespace std;
using int64 = long long;

struct Side {
    vector<int64> dist; // increasing distance from 0
    vector<int64> val;  // A_i - dist_i, same order as dist
    vector<int64> prefPos; // prefix sums of max(0, val)
    vector<int64> sortedValDesc;
    vector<int64> prefSorted; // prefix sums of sortedValDesc
    void build() {
        prefPos.assign(val.size() + 1, 0);
        for (size_t i = 0; i < val.size(); i++)
            prefPos[i + 1] = prefPos[i] + max<int64>(0, val[i]);
        sortedValDesc = val;
        sort(sortedValDesc.begin(), sortedValDesc.end(), greater<int64>());
        prefSorted.assign(sortedValDesc.size() + 1, 0);
        for (size_t i = 0; i < sortedValDesc.size(); i++)
            prefSorted[i + 1] = prefSorted[i] + sortedValDesc[i];
    }
    // total stock remaining on this side at time t
    int64 G(int64 t) const {
        // count of val > t in the descending array
        int lo = 0, hi = (int)sortedValDesc.size();
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (sortedValDesc[mid] > t) lo = mid + 1;
            else hi = mid;
        }
        return prefSorted[lo] - (int64)lo * t;
    }
    // yield of a trip starting at 0 reaching the k-th pharmacy (k >= 1)
    int64 Y(int k) const { return prefPos[k]; }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int64> X(N), A(N);
    for (auto& x : X) cin >> x;
    for (auto& a : A) cin >> a;
    Side L, R;
    for (int i = N - 1; i >= 0; i--)
        if (X[i] < 0) { L.dist.push_back(-X[i]); L.val.push_back(A[i] + X[i]); }
    for (int i = 0; i < N; i++)
        if (X[i] > 0) { R.dist.push_back(X[i]); R.val.push_back(A[i] - X[i]); }
    L.build();
    R.build();
    int64 ans = 0;
    // first trip to side S1 reaching k, second trip cleans side S2
    auto sweep = [&](const Side& S1, const Side& S2) {
        ans = max(ans, S2.G(0)); // zero or one trip: just clean S2 at t=0
        for (size_t k = 1; k <= S1.dist.size(); k++) {
            int64 total = S1.Y((int)k) + S2.G(2 * S1.dist[k - 1]);
            ans = max(ans, total);
        }
    };
    sweep(L, R);
    sweep(R, L);
    cout << ans << "\n";
    return 0;
}
