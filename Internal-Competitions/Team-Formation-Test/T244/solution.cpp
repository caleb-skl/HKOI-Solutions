#include <vector>
#include <utility>
#include <algorithm>
using namespace std;

vector<int> travel(int t);
bool ask(vector<int> a, vector<int> b);

// ---------- base-4 digit arrays (little-endian, digits 0..3) ----------
// d = d * m + a for small non-negative m, a.
static void mulAdd(vector<int> &d, int m, int a) {
    long long carry = a;
    for (size_t i = 0; i < d.size(); i++) {
        long long cur = (long long)d[i] * m + carry;
        d[i] = int(cur % 4);
        carry = cur / 4;
    }
    while (carry > 0) {
        d.push_back(int(carry % 4));
        carry /= 4;
    }
    if (d.empty()) d.push_back(0);
}

// Returns d mod m, replacing d by d / m.
static int divMod(vector<int> &d, int m) {
    long long rem = 0;
    for (int i = (int)d.size() - 1; i >= 0; i--) {
        long long cur = rem * 4 + d[i];
        d[i] = int(cur / m);
        rem = cur % m;
    }
    while (d.size() > 1 && d.back() == 0) d.pop_back();
    return int(rem);
}

// Number of base-4 digits of N! - 1, i.e. ceil(log_4(N!)); 0 for N <= 1.
static int digitCount(int N) {
    if (N <= 1) return 0;
    vector<int> r = {0};
    mulAdd(r, 1, N - 1);                    // L_0 max
    for (int i = 1; i < N; i++) mulAdd(r, N - i, N - 1 - i);
    while (r.size() > 1 && r.back() == 0) r.pop_back();
    if (r.size() == 1 && r[0] == 0) return 0;
    return (int)r.size();
}

// ---------- Alice: encode the preorder C into a tree ----------
// Vertices 1..4 are hubs in a path. Digit node 5+j (j = 0..D-1) is attached
// to hub (digit_j + 1), where digit_j is the j-th base-4 digit (little
// endian) of the factorial rank of C. K = 4 + D vertices in total.
vector<pair<int, int>> Alice(int N, vector<int> C) {
    // Lehmer code of C.
    vector<int> L(N, 0);
    vector<int> used(N + 1, 0);
    for (int i = 0; i < N; i++) {
        int smallerUsed = 0;
        for (int v = 1; v < C[i]; v++) smallerUsed += used[v];
        L[i] = (C[i] - 1) - smallerUsed;
        used[C[i]] = 1;
    }
    // Factorial rank of C as base-4 digits (Horner).
    vector<int> r = {0};
    if (N >= 1) {
        mulAdd(r, 1, L[0]);
        for (int i = 1; i < N; i++) mulAdd(r, N - i, L[i]);
    }
    int D = digitCount(N);
    vector<pair<int, int>> edges;
    edges.push_back({1, 2});
    edges.push_back({2, 3});
    edges.push_back({3, 4});
    for (int j = 0; j < D; j++) {
        int digit = (j < (int)r.size()) ? r[j] : 0;
        edges.push_back({5 + j, digit + 1});
    }
    return edges;
}

// ---------- Bob: decode C, then reconstruct the tree with ask() ----------
vector<pair<int, int>> Bob(int N, int s, vector<int> d) {
    int D = digitCount(N);
    vector<vector<int>> seen(N + 5 + D); // neighbour lists in Alice's tree
    vector<char> have(4 + D + 1, 0);
    seen[s] = d;
    int cur = s;
    auto go = [&](int t) {
        vector<int> nb = travel(t);
        seen[t] = nb;
        have[t] = 1;
        cur = t;
    };
    int hub;
    if (s >= 5) { hub = d[0]; go(hub); }  // digit node: d = {its hub}
    else hub = s;
    have[hub] = 1;
    // Visit all four hubs: sweep from the nearer end of the hub path.
    if (hub <= 2) {
        if (cur != 1) go(1);
        go(2); go(3); go(4);
    } else {
        if (cur != 4) go(4);
        go(3); go(2); go(1);
    }
    // Decode the base-4 digits of the rank of C.
    vector<int> dig(D, 0);
    for (int h = 1; h <= 4; h++)
        for (int v : seen[h])
            if (v >= 5) dig[v - 5] = h - 1;
    // Rank -> Lehmer code -> permutation C.
    vector<int> L(N, 0);
    vector<int> R = dig;
    for (int m = 2; m <= N; m++) L[N - m] = divMod(R, m);
    vector<int> avail;
    for (int v = 1; v <= N; v++) avail.push_back(v);
    vector<int> C(N);
    for (int i = 0; i < N; i++) {
        C[i] = avail[L[i]];
        avail.erase(avail.begin() + L[i]);
    }
    // Reconstruct: parent of C[i] is its unique neighbour among earlier
    // vertices and lies on the active path (root .. C[i-1]).
    vector<pair<int, int>> edges;
    if (N == 1) return edges;
    vector<int> path;
    path.push_back(C[0]);
    vector<int> S, S2;
    for (int i = 1; i < N; i++) {
        int x = C[i];
        int parentPos = 0;
        int m = (int)path.size();
        if (m > 1) {
            int prevW = 0, found = 0;
            for (int w = 1;; w *= 2) {
                int ww = min(w, m);
                S.assign(path.begin() + (m - ww), path.end());
                if (ask({x}, S)) {
                    int lo = m - ww, hi = m - 1 - prevW;
                    while (lo < hi) {
                        int mid = (lo + hi) / 2;
                        S2.assign(path.begin() + lo, path.begin() + mid + 1);
                        if (ask({x}, S2)) hi = mid;
                        else lo = mid + 1;
                    }
                    found = lo;
                    break;
                }
                prevW = ww;
                if (ww == m) { found = 0; break; } // cannot happen
            }
            parentPos = found;
        }
        edges.push_back({path[parentPos], x});
        path.resize(parentPos + 1);
        path.push_back(x);
    }
    return edges;
}
