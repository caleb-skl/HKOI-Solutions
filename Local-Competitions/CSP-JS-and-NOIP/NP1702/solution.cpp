#include <bits/stdc++.h>
using namespace std;

// NP1702 Librarian: for each reader (len, demand), find the
// smallest book code whose last len decimal digits equal demand.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("librarian.in", "r", stdin)) return 0;
    if (!freopen("librarian.out", "w", stdout)) return 0;
    int n, q;
    if (!(cin >> n >> q)) return 0;
    long long pow10[10];
    pow10[0] = 1;
    for (int i = 1; i < 10; i++) pow10[i] = pow10[i - 1] * 10;
    map<pair<int,long long>, long long> best;
    for (int i = 0; i < n; i++) {
        long long b; cin >> b;
        for (int len = 1; len <= 8; len++) {
            auto key = make_pair(len, b % pow10[len]);
            auto it = best.find(key);
            if (it == best.end() || b < it->second) best[key] = b;
        }
    }
    for (int i = 0; i < q; i++) {
        int len; long long d;
        cin >> len >> d;
        auto it = best.find({len, d});
        cout << (it == best.end() ? -1 : it->second) << '\n';
    }
    return 0;
}
