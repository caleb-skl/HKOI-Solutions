// M1121 Sausage Tasting
// On day d he eats d distinct types, one sausage of each; type i
// can be eaten on at most Q_i days in total.  Maximise the number
// of days D.
// For a given D this is a (0,1)-matrix problem: rows are days with
// sums 1..D, columns are types with sums at most Q_i.  By the
// Fulkerson-Chen-Anstee / Gale-Ryser conditions, such a matrix
// exists iff for every s = 1..D the s largest day demands fit the
// columns: s(2D - s + 1)/2 <= sum_i min(s, Q_i).  Feasibility is
// monotone in D (drop the last day of a D-day schedule), so binary
// search the largest feasible D (also capped by N, since day D
// needs D distinct types).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> Q(N);
    int qmax = 0;
    for (int i = 0; i < N; i++) {
        cin >> Q[i];
        qmax = max(qmax, Q[i]);
    }
    // F[s] = sum_i min(s, Q_i), for s = 0..N (s never needs to exceed N)
    int S = N;
    vector<long long> freq(qmax + 2, 0);
    for (int q : Q) freq[q]++;
    vector<long long> F(S + 1, 0);
    for (int s = 1; s <= S; s++) {
        long long sum = 0;
        for (int q : Q) sum += min(s, q);
        F[s] = sum;
    }
    auto feasible = [&](int D) {
        for (int s = 1; s <= D; s++) {
            long long need = 1LL * s * (2LL * D - s + 1) / 2;
            if (need > F[s]) return false;
        }
        return true;
    };
    int lo = 0, hi = N;
    while (lo < hi) {
        int mid = (lo + hi + 1) / 2;
        if (feasible(mid)) lo = mid;
        else hi = mid - 1;
    }
    cout << lo << "\n";
    return 0;
}
