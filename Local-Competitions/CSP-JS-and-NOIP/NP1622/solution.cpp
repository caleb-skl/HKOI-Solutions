#include <bits/stdc++.h>
using namespace std;

// NP1622: three-queue simulation with a global growth
// offset. A worm's actual length is stored + add, where add
// = q * (seconds already elapsed). The initial worms sorted
// descending form queue 0; the two pieces of each cut go to
// queues 1 and 2 with stored = piece - q * (current second),
// and each piece queue is non-increasing in stored value
// (because consecutive cut lengths grow by at most q), so
// the longest worm is always at one of the three fronts.
// After m seconds the three queues merge in descending
// order for the final ranking.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("earthworm.in", "r", stdin)) return 0;
    if (!freopen("earthworm.out", "w", stdout)) return 0;
    int n;
    long long m, q, u, v;
    int t;
    if (!(cin >> n >> m >> q >> u >> v >> t)) return 0;
    vector<long long> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    sort(a.begin(), a.end(), greater<long long>());
    vector<long long> q1(m ? m : 1), q2(m ? m : 1);
    size_t h0 = 0, h1 = 0, t1 = 0, h2 = 0, t2 = 0;
    string out1, out2;
    auto getFront = [&](int which) -> long long {
        if (which == 0) return h0 < a.size() ? a[h0] : LLONG_MIN;
        if (which == 1) return h1 < t1 ? q1[h1] : LLONG_MIN;
        return h2 < t2 ? q2[h2] : LLONG_MIN;
    };
    for (long long s = 1; s <= m; s++) {
        long long f0 = getFront(0), f1 = getFront(1), f2 = getFront(2);
        long long best;
        int which;
        if (f0 >= f1 && f0 >= f2) { which = 0; best = f0; h0++; }
        else if (f1 >= f2)        { which = 1; best = f1; h1++; }
        else                      { which = 2; best = f2; h2++; }
        long long x = best + q * (s - 1);  // actual length
        if (s % t == 0) {
            out1.append(to_string(x));
            out1.push_back(' ');
        }
        long long piece1 = (long long)((__int128)u * x / v);
        long long piece2 = x - piece1;
        q1[t1++] = piece1 - q * s;
        q2[t2++] = piece2 - q * s;
    }
    // merge the three queues (each non-increasing in stored value)
    long long total = (long long)n + m;
    long long addFinal = q * m;
    long long rank = 0;
    while (h0 < a.size() || h1 < t1 || h2 < t2) {
        long long f0 = getFront(0), f1 = getFront(1), f2 = getFront(2);
        long long best;
        if (f0 >= f1 && f0 >= f2) { best = f0; h0++; }
        else if (f1 >= f2)        { best = f1; h1++; }
        else                      { best = f2; h2++; }
        rank++;
        if (rank % t == 0) {
            out2.append(to_string(best + addFinal));
            out2.push_back(' ');
        }
    }
    if (!out1.empty() && out1.back() == ' ') out1.pop_back();
    if (!out2.empty() && out2.back() == ' ') out2.pop_back();
    cout << out1 << "\n" << out2 << "\n";
    return 0;
}
