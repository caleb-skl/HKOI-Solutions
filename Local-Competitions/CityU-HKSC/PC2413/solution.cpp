#include <bits/stdc++.h>
using namespace std;

// PC2413: in round t (0-based) Alice shows A[t mod N] and
// Bob shows B[t mod M]. With g = gcd(N, M), the pair (i, j)
// occurs for some t iff i and j are congruent modulo g,
// and over the N * M rounds each such pair occurs exactly
// g times. So group both decks by index residue mod g and,
// within each class, count pairs a > b, a < b, a = b by
// sorting; multiply by g.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<long long> A(N), B(M);
    for (int i = 0; i < N; i++) cin >> A[i];
    for (int j = 0; j < M; j++) cin >> B[j];
    int g = std::gcd(N, M);
    long long winA = 0, winB = 0, draw = 0;
    vector<long long> as, bs;
    for (int r = 0; r < g; r++) {
        as.clear(); bs.clear();
        for (int i = r; i < N; i += g) as.push_back(A[i]);
        for (int j = r; j < M; j += g) bs.push_back(B[j]);
        sort(bs.begin(), bs.end());
        for (long long a : as) {
            long long less = lower_bound(bs.begin(), bs.end(), a) - bs.begin();
            long long leq = upper_bound(bs.begin(), bs.end(), a) - bs.begin();
            winA += less;
            draw += leq - less;
            winB += (long long)bs.size() - leq;
        }
    }
    cout << winA * g << "\n" << winB * g << "\n" << draw * g << "\n";
    return 0;
}
