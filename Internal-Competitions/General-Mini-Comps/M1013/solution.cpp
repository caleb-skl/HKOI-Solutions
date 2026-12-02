// M1013 Showstopper
// Each act is the arithmetic progression X, X + Z, X + 2Z, ...
// while the term is <= Y.  Exactly one value (or none) appears an
// odd number of times across all acts; find it and its count.
// Let F(t) = (number of terms <= t over all acts) mod 2.  Since
// only the corrupted value v has odd multiplicity, F(t) = 0 for
// t < v and F(t) = 1 for t >= v, so v is the smallest t with
// F(t) odd -- binary search over [1, 1e9], each F evaluation is
// O(N).  The count of v is then summed act by act.
// Edge cases: an act with X > Y is empty.  Z = 0 with X <= Y is
// ill-defined in the statement (the progression never grows);
// this solution treats such an act as the single value X
// occurring once.  If F(1e9) = 0 there is no corruption.
#include <bits/stdc++.h>
using namespace std;
using int64 = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int64> X(N), Y(N), Z(N);
    int64 ymax = 0;
    for (int i = 0; i < N; i++) {
        cin >> X[i] >> Y[i] >> Z[i];
        ymax = max(ymax, Y[i]);
    }
    auto termsLE = [&](int i, int64 t) -> int64 {
        int64 hi = min(t, Y[i]);
        if (hi < X[i]) return 0;
        if (Z[i] == 0) return 1; // degenerate act: value X once
        return (hi - X[i]) / Z[i] + 1;
    };
    auto F = [&](int64 t) -> int {
        int64 s = 0;
        for (int i = 0; i < N; i++) s += termsLE(i, t) & 1LL;
        return (int)(s & 1LL);
    };
    if (F(ymax) == 0) {
        cout << "No corruption\n";
        return 0;
    }
    int64 lo = 1, hi = ymax;
    while (lo < hi) {
        int64 mid = lo + (hi - lo) / 2;
        if (F(mid) == 1) hi = mid;
        else lo = mid + 1;
    }
    int64 v = lo;
    int64 cnt = 0;
    for (int i = 0; i < N; i++) {
        if (Z[i] == 0) {
            if (X[i] == v && X[i] <= Y[i]) cnt += 1;
        } else if (X[i] <= v && v <= Y[i] && (v - X[i]) % Z[i] == 0) {
            cnt += 1;
        }
    }
    cout << v << ' ' << cnt << "\n";
    return 0;
}
