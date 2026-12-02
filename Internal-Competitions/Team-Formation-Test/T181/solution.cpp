#include <bits/stdc++.h>
using namespace std;

string toString(__int128 v) {
    if (v == 0) return "0";
    bool neg = v < 0;
    if (neg) v = -v;
    string s;
    while (v > 0) { s.push_back('0' + int(v % 10)); v /= 10; }
    if (neg) s.push_back('-');
    reverse(s.begin(), s.end());
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> S(N + 1);
    for (int i = 1; i <= N; i++) cin >> S[i];
    vector<long long> PT(N + 1, 0);
    for (int i = 1; i <= N; i++) { long long t; cin >> t; PT[i] = PT[i - 1] + t; }
    // For each r, keep the distinct gcds of subarrays ending at r, each with
    // (count of left endpoints, sum of PT[l-1] over those endpoints).
    // Answer for value g accumulates PT[r]*count - sumPT over all r.
    unordered_map<int, __int128> ans;
    ans.reserve(1 << 20);
    vector<pair<int, pair<long long, long long>>> prev, cur;
    for (int r = 1; r <= N; r++) {
        cur.clear();
        cur.push_back({S[r], {1, PT[r - 1]}});
        for (auto &e : prev) {
            int g = std::gcd(e.first, S[r]);
            if (g == cur.back().first) {
                cur.back().second.first += e.second.first;
                cur.back().second.second += e.second.second;
            } else {
                cur.push_back({g, e.second});
            }
        }
        for (auto &e : cur) {
            __int128 add = (__int128)PT[r] * e.second.first - (__int128)e.second.second;
            auto it = ans.find(e.first);
            if (it == ans.end()) ans.emplace(e.first, add);
            else it->second += add;
        }
        prev.swap(cur);
    }
    int Q; cin >> Q;
    string out;
    for (int i = 0; i < Q; i++) {
        int x; cin >> x;
        auto it = ans.find(x);
        out += (it == ans.end() ? string("0") : toString(it->second));
        out += '\n';
    }
    cout << out;
    return 0;
}
