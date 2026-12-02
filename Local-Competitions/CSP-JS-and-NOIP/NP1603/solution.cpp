#include <bits/stdc++.h>
using namespace std;

// NP1603: sliding window over ships in arrival order. Keep a
// queue of the ships inside (t_i - 86400, t_i] and a frequency
// count per nationality; the answer for ship i is the number
// of nationalities with a positive count when ship i has been
// added and all ships at time <= t_i - 86400 have been removed.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("port.in", "r", stdin)) return 0;
    if (!freopen("port.out", "w", stdout)) return 0;
    int n;
    if (!(cin >> n)) return 0;
    vector<int> cnt(100001, 0);
    int distinct = 0;
    queue<pair<long long, vector<int>>> win;
    string out;
    for (int i = 0; i < n; i++) {
        long long t;
        int k;
        cin >> t >> k;
        vector<int> xs(k);
        for (int j = 0; j < k; j++) cin >> xs[j];
        while (!win.empty() && win.front().first <= t - 86400) {
            for (int x : win.front().second)
                if (--cnt[x] == 0) distinct--;
            win.pop();
        }
        for (int x : xs)
            if (cnt[x]++ == 0) distinct++;
        win.push({t, std::move(xs)});
        out.append(to_string(distinct));
        out.push_back('\n');
    }
    cout << out;
    return 0;
}
