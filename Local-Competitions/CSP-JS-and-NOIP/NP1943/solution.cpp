#include <bits/stdc++.h>
using namespace std;

string toString(__int128 v) {
    if (v == 0) return "0";
    string s;
    while (v > 0) {
        s.push_back('0' + (int)(v % 10));
        v /= 10;
    }
    reverse(s.begin(), s.end());
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("grid.in", "r", stdin)) return 0;
    if (!freopen("grid.out", "w", stdout)) return 0;
    long long n, m;
    if (!(cin >> n >> m)) return 0;
    vector<long long> a(n), b(m);
    for (auto &x : a) cin >> x;
    for (auto &x : b) cin >> x;
    __int128 ans;
    if (n == 1) {
        ans = (__int128)(m - 1) * a[0];
        cout << toString(ans) << "\n";
        return 0;
    }
    if (m == 1) {
        ans = (__int128)(n - 1) * b[0];
        cout << toString(ans) << "\n";
        return 0;
    }
    // Number of connected components of the grid after all edges of
    // weight <= w are added, where al rows and be columns are active.
    auto comp = [&](long long al, long long be) -> __int128 {
        if (al == 0 && be == 0) return (__int128)n * m;
        if (al == 0) return (__int128)be + (__int128)(m - be) * n;
        if (be == 0) return (__int128)al + (__int128)(n - al) * m;
        return 1 + (__int128)(n - al) * (m - be);
    };
    vector<pair<long long, int>> ev;
    ev.reserve(n + m);
    for (auto w : a) ev.emplace_back(w, 0);
    for (auto w : b) ev.emplace_back(w, 1);
    sort(ev.begin(), ev.end());
    long long al = 0, be = 0;
    ans = 0;
    for (size_t i = 0; i < ev.size();) {
        size_t j = i;
        long long ca = 0, cb = 0;
        while (j < ev.size() && ev[j].first == ev[i].first) {
            if (ev[j].second == 0) ca++;
            else cb++;
            j++;
        }
        __int128 before = comp(al, be);
        al += ca;
        be += cb;
        ans += (__int128)ev[i].first * (before - comp(al, be));
        i = j;
    }
    cout << toString(ans) << "\n";
    return 0;
}
