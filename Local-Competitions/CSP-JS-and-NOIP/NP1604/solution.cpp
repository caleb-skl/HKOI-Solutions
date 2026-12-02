#include <bits/stdc++.h>
using namespace std;

// NP1604: count by VALUE, not by item (all items sharing a
// value have identical counts). For a fixed even gap p = 2q
// between the A and B values:
//   S(t) = sum_{gamma >= t} cnt[gamma] * cnt[gamma + q]
//          (choices for the (C, D) value pair with C >= t)
//   T(t) = sum_{beta <= t} cnt[beta - p] * cnt[beta]
//          (choices for the (A, B) value pair with B <= t)
// A magic array needs gamma - beta > 3p, so for value v:
//   A(v) += cnt[v+p] * S(v + 4p + 1)
//   B(v) += cnt[v-p] * S(v + 3p + 1)
//   C(v) += cnt[v+q] * T(v - 6q - 1)
//   D(v) += cnt[v-q] * T(v - 7q - 1)
// Only p < n/3 can contribute. O(n^2) overall; the input is
// guaranteed uniformly random but the algorithm does not
// rely on that.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("magic.in", "r", stdin)) return 0;
    if (!freopen("magic.out", "w", stdout)) return 0;
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<int> x(m);
    vector<long long> cnt(n + 2, 0);
    for (int i = 0; i < m; i++) {
        cin >> x[i];
        cnt[x[i]]++;
    }
    vector<long long> ansA(n + 2, 0), ansB(n + 2, 0), ansC(n + 2, 0), ansD(n + 2, 0);
    vector<long long> S(n + 3, 0), T(n + 3, 0);
    for (int p = 2; 3 * p < n + 3 && p <= n; p += 2) {
        int q = p / 2;
        // suffix sums S
        S[n + 1] = 0;
        for (int g = n; g >= 1; g--) {
            long long add = (g + q <= n) ? cnt[g] * cnt[g + q] : 0;
            S[g] = S[g + 1] + add;
        }
        // prefix sums T
        T[0] = 0;
        for (int b = 1; b <= n; b++) {
            long long add = (b - p >= 1) ? cnt[b - p] * cnt[b] : 0;
            T[b] = T[b - 1] + add;
        }
        auto getS = [&](int t) -> long long {
            if (t > n + 1) return 0;
            if (t < 1) t = 1;
            return S[t];
        };
        auto getT = [&](int t) -> long long {
            if (t < 0) return 0;
            if (t > n) t = n;
            return T[t];
        };
        for (int v = 1; v <= n; v++) {
            if (cnt[v] == 0) continue;
            if (v + p <= n && cnt[v + p]) ansA[v] += cnt[v + p] * getS(v + 4 * p + 1);
            if (v - p >= 1 && cnt[v - p]) ansB[v] += cnt[v - p] * getS(v + 3 * p + 1);
            if (v + q <= n && cnt[v + q]) ansC[v] += cnt[v + q] * getT(v - 6 * q - 1);
            if (v - q >= 1 && cnt[v - q]) ansD[v] += cnt[v - q] * getT(v - 7 * q - 1);
        }
    }
    string out;
    for (int i = 0; i < m; i++) {
        int v = x[i];
        out.append(to_string(ansA[v]));
        out.push_back(' ');
        out.append(to_string(ansB[v]));
        out.push_back(' ');
        out.append(to_string(ansC[v]));
        out.push_back(' ');
        out.append(to_string(ansD[v]));
        out.push_back('\n');
    }
    cout << out;
    return 0;
}
