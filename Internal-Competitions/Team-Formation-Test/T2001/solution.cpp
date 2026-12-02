#include <bits/stdc++.h>
using namespace std;
int dayIdx(const string& s) {
    static const char* names[7] = {"Monday","Tuesday","Wednesday","Thursday","Friday","Saturday","Sunday"};
    for (int i = 0; i < 7; i++) if (s == names[i]) return i;
    return -1; // Weekdays
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const char* names[7] = {"Monday","Tuesday","Wednesday","Thursday","Friday","Saturday","Sunday"};
    int N;
    if (!(cin >> N)) return 0;
    const int WEEK = 7 * 1440;
    vector<char> slot(WEEK, 0);
    for (int i = 0; i < N; i++) {
        int hh, mm; string d;
        cin >> hh >> mm >> d;
        int t = hh * 60 + mm;
        int di = dayIdx(d);
        if (di >= 0) slot[di * 1440 + t] = 1;
        else for (int dd = 0; dd < 5; dd++) slot[dd * 1440 + t] = 1; // Weekdays Mon-Fri
    }
    vector<int> nxt(2 * WEEK + 1, INT_MAX);
    for (int i = 2 * WEEK - 1; i >= 0; i--) nxt[i] = slot[i % WEEK] ? i : nxt[i + 1];
    int Q; cin >> Q;
    while (Q--) {
        int hh, mm; string d;
        cin >> hh >> mm >> d;
        int di = dayIdx(d);
        int pos = di * 1440 + hh * 60 + mm + 1; // sleep at hh:mm:30; first ring minute > mm on day d
        int ans = nxt[pos];
        int day = (ans / 1440) % 7, t = ans % 1440;
        cout << setw(2) << setfill('0') << (t / 60) << ' ' << setw(2) << setfill('0') << (t % 60) << ' ' << names[day] << "\n";
        cout << setfill(' ');
    }
    return 0;
}
