// M1703 Photo Collage
// Count exact covers of the 6 members by photos (distinct
// by index): DP over the 64 member masks, one pass per
// photo (0/1 style, reading the previous DP state).
// Counts can exceed 64 bits (e.g. 1600 copies of each
// singleton give 1600^6 ~ 1.7e19), so use unsigned
// __int128 and print it digit by digit.
#include <bits/stdc++.h>
using namespace std;

string toString(unsigned __int128 v) {
    if (v == 0) return "0";
    string s;
    while (v > 0) {
        s += char('0' + (int)(v % 10));
        v /= 10;
    }
    reverse(s.begin(), s.end());
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    const vector<string> names = {"Sowon", "Yerin", "Eunha", "Yuju", "SinB", "Umji"};
    vector<int> photo;
    string line;
    getline(cin, line);
    for (int i = 0; i < N; i++) {
        getline(cin, line);
        int mask = 0;
        string cur;
        stringstream ss(line);
        while (getline(ss, cur, ',')) {
            for (int m = 0; m < 6; m++)
                if (cur == names[m]) mask |= 1 << m;
        }
        photo.push_back(mask);
    }
    vector<unsigned __int128> dp(64, 0), ndp(64, 0);
    dp[0] = 1;
    for (int p : photo) {
        ndp = dp;
        for (int mask = 0; mask < 64; mask++) {
            if (dp[mask] && !(mask & p)) ndp[mask | p] += dp[mask];
        }
        dp = ndp;
    }
    cout << toString(dp[63]) << "\n";
    return 0;
}
