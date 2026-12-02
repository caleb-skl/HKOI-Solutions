#include <bits/stdc++.h>
using namespace std;

// NP1623: coordinates are exact hundredths; scale them to
// integers X, Y. A parabola y = a x^2 + b x through pigs i, j
// (X_i != X_j) has a = 100 (Y_i X_j - Y_j X_i) /
// (X_i X_j (X_i - X_j)), so a < 0 is an exact integer sign
// test, and pig k lies on it iff the integer determinant
// | X^2  X  100Y | over rows i, j, k is zero. Collect the
// kill-mask of every valid pair (and every singleton), then
// run a set-cover DP over masks: dp[S] = min birds, always
// covering the lowest set bit of S first. n <= 18.

static long long llgcd(long long a, long long b) { return std::gcd(a, b); }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("angrybirds.in", "r", stdin)) return 0;
    if (!freopen("angrybirds.out", "w", stdout)) return 0;
    int T;
    if (!(cin >> T)) return 0;
    string out;
    for (int tc = 0; tc < T; tc++) {
        int n, mm;
        cin >> n >> mm;
        vector<long long> X(n), Y(n);
        for (int i = 0; i < n; i++) {
            string xs, ys;
            cin >> xs >> ys;
            auto parse = [](const string &s) -> long long {
                // "12.34" -> 1234 (hundredths), exact
                long long ip = 0, fp = 0;
                size_t dot = s.find('.');
                ip = stoll(s.substr(0, dot));
                if (dot != string::npos) {
                    string f = s.substr(dot + 1);
                    while (f.size() < 2) f.push_back('0');
                    fp = stoll(f.substr(0, 2));
                }
                return ip * 100 + fp;
            };
            X[i] = parse(xs);
            Y[i] = parse(ys);
        }
        vector<int> masks;
        for (int i = 0; i < n; i++) masks.push_back(1 << i);
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (X[i] == X[j]) continue;  // no parabola through both
                long long num = Y[i] * X[j] - Y[j] * X[i];       // sign of a numerator
                long long den = X[i] - X[j];                    // (X_i X_j > 0 omitted)
                if (num == 0) continue;                          // a == 0, not < 0
                if ((num > 0) == (den > 0)) continue;            // a > 0
                int mask = 0;
                for (int k = 0; k < n; k++) {
                    // det | X^2  X  100Y | for rows i, j, k
                    __int128 d =
                        (__int128)X[i] * X[i] * (X[j] * 100 * Y[k] - X[k] * 100 * Y[j])
                      - (__int128)X[i] * (X[j] * X[j] * 100 * Y[k] - X[k] * X[k] * 100 * Y[j])
                      + (__int128)100 * Y[i] * (X[j] * X[j] * X[k] - X[k] * X[k] * X[j]);
                    if (d == 0) mask |= 1 << k;
                }
                masks.push_back(mask);
            }
        }
        int SZ = 1 << n;
        const int INF = 1e9;
        vector<int> dp(SZ, INF);
        dp[0] = 0;
        for (int S = 1; S < SZ; S++) {
            int i = __builtin_ctz(S);  // lowest set bit must be covered
            int best = INF;
            for (int mask : masks) {
                if (mask & (1 << i)) best = min(best, dp[S & ~mask] + 1);
            }
            dp[S] = best;
        }
        out.append(to_string(dp[SZ - 1]));
        out.push_back('\n');
    }
    cout << out;
    return 0;
}
