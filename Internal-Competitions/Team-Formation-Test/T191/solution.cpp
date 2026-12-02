#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007LL;
long long modpow(long long a, long long e) {
    long long r = 1;
    while (e) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; }
    return r;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    string type;
    cin >> type;
    vector<long long> c(N);
    for (int i = 0; i < N; i++) cin >> c[i];
    vector<int> F;
    for (int i = 0; i < N; i++) if (type[i] == 'F') F.push_back(i);
    int k = (int)F.size();
    if (k == 0) { cout << 1 << "\n"; return 0; }
    vector<long long> g(k), cf(k);
    for (int i = 0; i < k; i++) {
        cf[i] = c[F[i]];
        int nxt = F[(i + 1) % k];
        long long cnt = 0;
        for (int j = (F[i] + 1) % N; j != nxt; j = (j + 1) % N) cnt++;
        g[i] = cnt;
    }
    vector<long long> h(k);
    long long H = 0;
    for (int i = 0; i < k; i++) { h[i] = g[i] - cf[i]; H += h[i]; }
    if (H < 0) { cout << 0 << "\n"; return 0; }
    // walk W[t] for t in [-1, 3k]; store shifted by +1: Wsh[t+1] = W[t]
    int SZ = 3 * k + 3;
    vector<long long> Wsh(SZ + 1, 0);
    auto W = [&](int t) -> long long& { return Wsh[t + 1]; };
    W(0) = 0;
    for (int t = 0; t < 3 * k + 1; t++) W(t + 1) = W(t) + h[(t + 1) % k];
    W(-1) = W(0) - h[0];
    // sparse table for RMQ max over W[0..3k]
    int M = 3 * k + 1;
    vector<long long> warr(M);
    for (int t = 0; t < M; t++) warr[t] = W(t);
    int LG = 1; while ((1 << LG) <= M) LG++;
    vector<vector<long long>> st(LG, vector<long long>(M));
    st[0] = warr;
    for (int j = 1; j < LG; j++)
        for (int i = 0; i + (1 << j) <= M; i++)
            st[j][i] = max(st[j - 1][i], st[j - 1][i + (1 << (j - 1))]);
    vector<int> lgv(M + 1, 0);
    for (int i = 2; i <= M; i++) lgv[i] = lgv[i / 2] + 1;
    auto rangeMax = [&](int l, int r) -> long long {
        int j = lgv[r - l + 1];
        return max(st[j][l], st[j][r - (1 << j) + 1]);
    };
    // rho(x) for x in [0, 2k)
    vector<long long> rho(2 * k), f(2 * k), D(2 * k);
    for (int x = 0; x < 2 * k; x++) {
        long long thr = W(x - 1);
        int lo = x, hi = x + k - 1; // W[x+k-1] = W[x-1] + H >= thr guaranteed
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (rangeMax(x, mid) >= thr) hi = mid; else lo = mid + 1;
        }
        rho[x] = lo - x;
        f[x] = rho[x] + 1;
        D[x] = x + rho[x];
    }
    // factorials
    vector<long long> fact(k, 1);
    for (int i = 1; i < k; i++) fact[i] = fact[i - 1] * i % MOD;
    long long factKm1 = (k >= 1) ? fact[k - 1] : 1;
    // prefix products of f over [0, 2k)
    vector<long long> pref(2 * k + 1, 1);
    for (int i = 0; i < 2 * k; i++) pref[i + 1] = pref[i] * (f[i] % MOD) % MOD;
    // inverses of pref (all values nonzero mod MOD)
    vector<long long> invPref(2 * k + 1, 1);
    if (2 * k >= 1) {
        invPref[2 * k] = modpow(pref[2 * k], MOD - 2);
        for (int i = 2 * k; i >= 1; i--) invPref[i - 1] = invPref[i] * (f[i - 1] % MOD) % MOD;
    }
    // sliding window maximum of D over [z+1, z+k-1]
    long long answer = 0;
    if (k == 1) {
        answer = 1; // H >= 0 already checked
    } else {
        deque<int> dq;
        // window for z: indices (z+1 .. z+k-1); start with z = 0 -> [1, k-1]
        for (int x = 1; x <= k - 1; x++) {
            while (!dq.empty() && D[dq.back()] <= D[x]) dq.pop_back();
            dq.push_back(x);
        }
        for (int z = 0; z < k; z++) {
            while (!dq.empty() && dq.front() < z + 1) dq.pop_front();
            long long mx = dq.empty() ? LLONG_MIN : D[dq.front()];
            if (mx <= (long long)z + k - 1) {
                // L(z) = (k-1)! / prod_{x in [z+1, z+k-1]} f(x)
                //      = (k-1)! * pref[z+1] / pref[z+k]
                answer = (answer + factKm1 * pref[z + 1] % MOD * invPref[z + k]) % MOD;
            }
            // slide: remove z+1, add z+k
            if (z + k < 2 * k) {
                int x = z + k;
                while (!dq.empty() && D[dq.back()] <= D[x]) dq.pop_back();
                dq.push_back(x);
            }
        }
    }
    cout << answer % MOD << "\n";
    return 0;
}
