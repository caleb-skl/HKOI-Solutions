// M2124 Division Assignment — variant B (array operations).
//
// Maintain an array A under two whole-array operations:
//   type 1, given K: A_i := floor(A_i / K) for all i
//   type 2:          A_i := A_i + 1       for all i
// and print the sum of A after every operation.
//
// The array is stored compressed: a list of (base value, count) pairs,
// sorted by value with distinct values, plus one global offset `add`;
// the actual value of an entry is base + add.
//
//   - Type 2 is O(1): add += 1 and sum += N.
//   - Type 1 with K = 1 is the identity: nothing changes.
//   - Type 1 with K >= 2 materialises the actual values and rebuilds the
//     list in one linear pass: floor((base + add) / K) is non-decreasing
//     in base, so equal images are adjacent and merge on the fly. The
//     offset is folded in and reset to 0. Cost O(D), D = number of
//     distinct values.
//
// Amortisation: let S = max(A) - min(A) be the spread. Type 2 preserves
// S; type 1 with K >= 2 sends S to at most S/K + 1 <= S/2 + 1, so S never
// grows and at least halves (up to the +1) at every real division. Since
// the distinct values are integers in an interval of length S,
// D <= min(N, S + 1). Hence a division costs O(min(N, S + 1)) while
// shrinking S geometrically: at most O(log(Amax / N)) divisions can run
// with S > N (each costing O(N)), and once S <= N the division costs form
// a geometric series summing to O(N). Total work is O(N log N + Q) plus
// O(N log Amax) of distinct-value processing — far inside the limits.
//
// All values stay non-negative, so C++ integer division is floor
// division. Values are at most 1e9 + Q and sums at most N * (1e9 + Q),
// comfortably inside int64.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    if (!(cin >> N >> Q)) return 0;
    vector<long long> a(N);
    for (int i = 0; i < N; ++i) cin >> a[i];
    sort(a.begin(), a.end());

    // Compressed entries: (base value, count), ascending, distinct.
    vector<pair<long long, long long>> ent;
    ent.reserve(N);
    long long sum = 0;
    for (int i = 0; i < N;) {
        int j = i;
        while (j < N && a[j] == a[i]) ++j;
        ent.emplace_back(a[i], j - i);
        sum += a[i] * (long long)(j - i);
        i = j;
    }

    long long add = 0;  // actual value = base + add
    vector<pair<long long, long long>> nxt;
    nxt.reserve(N);
    string out;
    out.reserve((size_t)Q * 8);

    for (int q = 0; q < Q; ++q) {
        int t;
        cin >> t;
        if (t == 2) {
            add += 1;
            sum += N;
        } else {  // t == 1
            long long K;
            cin >> K;
            if (K > 1) {
                nxt.clear();
                long long nsum = 0;
                for (const auto &p : ent) {
                    long long nv = (p.first + add) / K;
                    if (!nxt.empty() && nxt.back().first == nv)
                        nxt.back().second += p.second;
                    else
                        nxt.emplace_back(nv, p.second);
                    nsum += nv * p.second;
                }
                ent.swap(nxt);
                add = 0;
                sum = nsum;
            }
        }
        out.append(to_string(sum));
        out.push_back('\n');
    }
    cout << out;
    return 0;
}
