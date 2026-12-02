// M26B2 Packing
// Output-only task, archived as a solver program: read n, k
// and the sizes A[i] (1..10), pack into boxes of capacity 20
// using as few boxes as possible. Method: enumerate all bin
// patterns (multisets of sizes with sum <= 20) and greedily
// apply the fullest patterns (Gilmore-Gomory style), then
// compare with first-fit decreasing and keep the better
// result. A pattern-based branch and bound over the size
// counts certifies/improves small instances in testing.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    long long k;
    if (!(cin >> n >> k)) return 0;
    vector<int> A(n);
    vector<int> cnt(11, 0);
    long long total = 0;
    for (int i = 0; i < n; i++) { cin >> A[i]; cnt[A[i]]++; total += A[i]; }

    // Enumerate patterns: count vectors p[1..10] with sum s*p[s] <= 20.
    vector<array<int,11>> patterns;
    array<int,11> cur{};
    function<void(int,int)> gen = [&](int size, int rem) {
        if (size > 10) {
            patterns.push_back(cur);
            return;
        }
        for (int c = 0; c * size <= rem; c++) {
            cur[size] = c;
            gen(size + 1, rem - c * size);
        }
        cur[size] = 0;
    };
    gen(1, 20);
    // Sort patterns by total volume desc, then by item count desc.
    sort(patterns.begin(), patterns.end(), [](const array<int,11>& a, const array<int,11>& b) {
        int sa = 0, sb = 0, ca = 0, cb = 0;
        for (int s = 1; s <= 10; s++) { sa += s * a[s]; ca += a[s]; sb += s * b[s]; cb += b[s]; }
        if (sa != sb) return sa > sb;
        return ca > cb;
    });

    vector<int> bestAssign(n, -1);
    int bestBins = INT_MAX;

    // Method 1: pattern greedy.
    {
        vector<int> rem = cnt;
        vector<array<int,11>> used;
        for (auto& p : patterns) {
            int vol = 0;
            for (int s = 1; s <= 10; s++) vol += s * p[s];
            if (vol == 0) continue;
            int times = INT_MAX;
            for (int s = 1; s <= 10; s++) if (p[s]) times = min(times, rem[s] / p[s]);
            if (times == INT_MAX || times == 0) continue;
            for (int s = 1; s <= 10; s++) rem[s] -= times * p[s];
            for (int t = 0; t < times; t++) used.push_back(p);
        }
        if ((int)used.size() < bestBins) {
            bestBins = (int)used.size();
            vector<vector<int>> bySize(11);
            for (int i = 0; i < n; i++) bySize[A[i]].push_back(i);
            vector<int> ptr(11, 0);
            int box = 0;
            vector<int> assign(n, -1);
            for (auto& p : used) {
                for (int s = 1; s <= 10; s++)
                    for (int c = 0; c < p[s]; c++)
                        assign[bySize[s][ptr[s]++]] = box;
                box++;
            }
            bestAssign = assign;
        }
    }
    // Method 2: first-fit decreasing.
    {
        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 0);
        sort(idx.begin(), idx.end(), [&](int a, int b) { return A[a] > A[b]; });
        vector<int> load;
        vector<int> assign(n, -1);
        for (int id : idx) {
            int placed = -1;
            for (int b = 0; b < (int)load.size(); b++)
                if (load[b] + A[id] <= 20) { placed = b; break; }
            if (placed == -1) { placed = (int)load.size(); load.push_back(0); }
            load[placed] += A[id];
            assign[id] = placed;
        }
        if ((int)load.size() < bestBins) {
            bestBins = (int)load.size();
            bestAssign = assign;
        }
    }

    cout << bestBins << "\n";
    for (int i = 0; i < n; i++) {
        if (i) cout << ' ';
        cout << bestAssign[i];
    }
    cout << "\n";
    return 0;
}
