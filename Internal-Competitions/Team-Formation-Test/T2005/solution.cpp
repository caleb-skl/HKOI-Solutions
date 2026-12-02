#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, W;
    long long B;
    if (!(cin >> N >> W >> B)) return 0;
    int Np = N - W + 1;
    vector<long long> S(Np + 2, 0);
    for (int i = 1; i <= Np; i++) cin >> S[i];
    // A[i+W] = A[i] + S[i+1] - S[i]: each residue class mod W is determined by its
    // first element x_r = A[r]; A[r + kW] = x_r + D[r][k] with known offsets D.
    vector<long long> lo(W + 1), hi(W + 1), off(N + 1, 0);
    for (int r = 1; r <= W; r++) {
        long long mn = 0, mx = 0, cur = 0;
        off[r] = 0;
        for (int i = r + W; i <= N; i += W) {
            cur += S[i - W + 1] - S[i - W]; // A[i] - A[i-W] = S[i-W+1] - S[i-W]
            off[i] = cur;
            mn = min(mn, cur);
            mx = max(mx, cur);
        }
        lo[r] = -mn;
        hi[r] = B - mx;
        if (lo[r] > hi[r]) { cout << "No\n"; return 0; }
    }
    long long sumLo = 0, sumHi = 0;
    for (int r = 1; r <= W; r++) { sumLo += lo[r]; sumHi += hi[r]; }
    if (S[1] < sumLo || S[1] > sumHi) { cout << "No\n"; return 0; }
    vector<long long> x(W + 1);
    long long rem = S[1] - sumLo;
    for (int r = 1; r <= W; r++) {
        long long add = min(rem, hi[r] - lo[r]);
        x[r] = lo[r] + add;
        rem -= add;
    }
    vector<long long> A(N + 1);
    for (int r = 1; r <= W; r++)
        for (int i = r; i <= N; i += W) A[i] = x[r] + off[i];
    cout << "Yes\n";
    for (int i = 1; i <= N; i++) {
        if (i > 1) cout << ' ';
        cout << A[i];
    }
    cout << "\n";
    return 0;
}
