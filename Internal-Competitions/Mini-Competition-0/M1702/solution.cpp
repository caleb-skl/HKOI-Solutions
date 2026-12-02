// M1702 Archery
// An arrow's edge attains every distance from the origin
// between |d - R| and d + R, so its score is set by
// t = |d - R|: the largest zone value v with t <= 40(11-v)
// mm, or 0.  Inputs have one decimal place; scaling by 10
// makes everything integral, and t <= T is tested as
// d <= R + T and d >= R - T via squared distances.
#include <bits/stdc++.h>
using namespace std;
using int64 = long long;

int parseTenths(const string& s) {
    // "44.5", "-60.0", "0.0" -> tenths as integer
    bool neg = (!s.empty() && s[0] == '-');
    string t = neg ? s.substr(1) : s;
    size_t dot = t.find('.');
    int whole = stoi(t.substr(0, dot));
    int frac = (dot == string::npos) ? 0 : stoi(t.substr(dot + 1));
    int v = whole * 10 + frac;
    return neg ? -v : v;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    string rs;
    cin >> rs;
    int64 R = parseTenths(rs);
    int64 total = 0;
    for (int i = 0; i < N; i++) {
        string xs, ys;
        cin >> xs >> ys;
        int64 X = parseTenths(xs), Y = parseTenths(ys);
        int64 d2 = X * X + Y * Y; // (10 d)^2
        int score = 0;
        for (int v = 10; v >= 1; v--) {
            int64 T = 400LL * (11 - v); // zone radius in tenths
            bool ok = true;
            int64 hi = R + T;
            if (d2 > hi * hi) ok = false;
            int64 lo = R - T;
            if (lo > 0 && d2 < lo * lo) ok = false;
            if (ok) { score = v; break; }
        }
        total += score;
    }
    cout << total << "\n";
    return 0;
}
