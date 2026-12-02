// M1902 Zero and Scheduling Problem
// Merge both schedules' busy intervals inside 07:00-23:00
// and take the longest free gap; if none has positive
// length, print SAD.  Any valid activity string works.
#include <bits/stdc++.h>
using namespace std;

int parseTime(const string& s, size_t pos) {
    int h = stoi(s.substr(pos, 2));
    int m = stoi(s.substr(pos + 3, 2));
    return h * 60 + m;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    vector<pair<int, int>> busy;
    for (int rep = 0; rep < 2; rep++) {
        int cnt;
        string line;
        cin >> cnt;
        getline(cin, line);
        for (int i = 0; i < cnt; i++) {
            getline(cin, line);
            int s = parseTime(line, 0);
            int e = parseTime(line, 6);
            busy.push_back({s, e});
        }
    }
    sort(busy.begin(), busy.end());
    const int DAY0 = 7 * 60, DAY1 = 23 * 60;
    int cur = DAY0, bestLen = 0, bestS = DAY0, bestE = DAY0;
    for (auto& [s, e] : busy) {
        if (s > cur && s - cur > bestLen) {
            bestLen = s - cur; bestS = cur; bestE = s;
        }
        cur = max(cur, e);
    }
    if (DAY1 - cur > bestLen) {
        bestLen = DAY1 - cur; bestS = cur; bestE = DAY1;
    }
    if (bestLen <= 0) {
        cout << "SAD\n";
        return 0;
    }
    auto fmt = [](int t) {
        char buf[8];
        snprintf(buf, sizeof buf, "%02d:%02d", t / 60, t % 60);
        return string(buf);
    };
    cout << fmt(bestS) << '-' << fmt(bestE) << " Chat\n";
    return 0;
}
