#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("tree.in", "r", stdin)) return 0;
    if (!freopen("tree.out", "w", stdout)) return 0;
    int n;
    if (!(cin >> n)) return 0;
    vector<unsigned long long> v(n + 1);
    for (int i = 1; i <= n; i++) cin >> v[i];
    vector<int> L(n + 1), R(n + 1);
    for (int i = 1; i <= n; i++) cin >> L[i] >> R[i];
    // iterative postorder
    vector<int> order;
    order.reserve(n);
    vector<int> stack = {1};
    while (!stack.empty()) {
        int u = stack.back();
        stack.pop_back();
        order.push_back(u);
        if (L[u] != -1) stack.push_back(L[u]);
        if (R[u] != -1) stack.push_back(R[u]);
    }
    const unsigned long long A = 0x9E3779B97F4A7C15ULL;
    const unsigned long long B = 0xC2B2AE3D27D4EB4FULL;
    const unsigned long long C = 0x165667B19E3779F9ULL;
    const unsigned long long D = 0x27D4EB2F165667C5ULL;
    const unsigned long long SENT = 0x9E3779B97F4A7C15ULL ^ 0xD1B54A32D192ED03ULL;
    auto splitmix = [](unsigned long long x) {
        x += 0x9E3779B97F4A7C15ULL;
        x = (x ^ (x >> 30)) * 0xBF58476D1CE4E5B9ULL;
        x = (x ^ (x >> 27)) * 0x94D049BB133111EBULL;
        return x ^ (x >> 31);
    };
    vector<unsigned long long> H(n + 1), Mh(n + 1);
    vector<int> sz(n + 1);
    int best = 1;
    for (int idx = n - 1; idx >= 0; idx--) {
        int u = order[idx];
        unsigned long long hl = (L[u] == -1 ? SENT : H[L[u]]);
        unsigned long long hr = (R[u] == -1 ? SENT : H[R[u]]);
        unsigned long long ml = (L[u] == -1 ? SENT : Mh[L[u]]);
        unsigned long long mr = (R[u] == -1 ? SENT : Mh[R[u]]);
        H[u] = splitmix(v[u] * A + hl * B + hr * C + D);
        Mh[u] = splitmix(v[u] * A + mr * B + ml * C + D);
        sz[u] = 1 + (L[u] == -1 ? 0 : sz[L[u]]) + (R[u] == -1 ? 0 : sz[R[u]]);
        if (H[u] == Mh[u]) best = max(best, sz[u]);
    }
    cout << best << "\n";
    return 0;
}
