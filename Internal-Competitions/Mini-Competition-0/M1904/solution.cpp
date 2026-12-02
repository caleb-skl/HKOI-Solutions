// M1904 Zero and Speed Dating
// Simulate the circle with a doubly linked list and a
// priority queue of adjacent pairs keyed by
// (|a_i - a_j|, smaller member).  The key is a strict
// total order on live pairs (two pairs sharing the same
// smaller member would need equal differences to that
// member's two neighbours, forcing equal neighbour
// values).  Stale queue entries are detected by checking
// both members are alive and still adjacent.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<long long> a(N);
    for (auto& x : a) cin >> x;
    vector<int> L(N), R(N);
    vector<char> alive(N, 1);
    for (int i = 0; i < N; i++) {
        L[i] = (i + N - 1) % N;
        R[i] = (i + 1) % N;
    }
    using Entry = tuple<__int128, long long, int, int>; // (diff, minVal, u, v)
    priority_queue<Entry, vector<Entry>, greater<Entry>> pq;
    auto pushPair = [&](int u, int v) {
        __int128 d = a[u] > a[v] ? (__int128)a[u] - a[v] : (__int128)a[v] - a[u];
        pq.push({d, min(a[u], a[v]), u, v});
    };
    for (int i = 0; i < N; i++) pushPair(i, R[i]);
    string out;
    int remaining = N;
    while (remaining > 1) {
        auto [d, mn, u, v] = pq.top();
        pq.pop();
        if (!alive[u] || !alive[v] || R[u] != v) continue;
        int w = (a[u] < a[v]) ? u : v; // smaller member is removed
        int x = L[w], y = R[w];
        alive[w] = 0;
        R[x] = y;
        L[y] = x;
        remaining--;
        out += to_string(a[w]);
        out += (remaining > 1 ? ' ' : '\n');
        if (remaining > 1) pushPair(x, y);
    }
    cout << out;
    return 0;
}
