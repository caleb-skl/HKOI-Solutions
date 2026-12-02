// M1724 Guess the Number
// Let G(c) be the largest interval size whose unknown value can be
// determined with worst-case cost at most c, where a guess costs A
// on answer 0 (X <= K) and B on answer 1 (X > K).  The first guess
// splits the interval into a part of size G(c - A) and a part of
// size G(c - B), so G(0) = 1 and G(c) = max(1, G(c - A) + G(c - B))
// for c >= 1 (terms with negative budget are 0).  The answer is
// the smallest c with G(c) >= N.  Values are capped at INF > 1e18.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N, A, B;
    if (!(cin >> N >> A >> B)) return 0;
    if (N <= 1) {
        cout << 0 << "\n";
        return 0;
    }
    const long long INF = (long long)4e18;
    vector<long long> G;
    G.reserve(1 << 20);
    G.push_back(1); // G(0)
    for (long long c = 1;; c++) {
        long long ga = (c - A >= 0) ? G[c - A] : 0;
        long long gb = (c - B >= 0) ? G[c - B] : 0;
        __int128 s = (__int128)ga + gb;
        long long v = s > INF ? INF : (long long)s;
        if (v < 1) v = 1;
        G.push_back(v);
        if (v >= N) {
            cout << c << "\n";
            return 0;
        }
    }
}
