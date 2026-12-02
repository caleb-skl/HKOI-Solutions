#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// PC2212: two weapons are the same type iff their
// strings are anagrams. The number of upgradeable
// pairs is the sum over anagram classes of C(cnt, 2).

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    unordered_map<string, ll> cnt;
    cnt.reserve(N * 2);
    string s;
    for (int i = 0; i < N; i++) {
        cin >> s;
        string key = s;
        sort(key.begin(), key.end());
        cnt[key]++;
    }
    ll ans = 0;
    for (auto& kv : cnt) ans += kv.second * (kv.second - 1) / 2;
    cout << ans << "\n";
    return 0;
}
