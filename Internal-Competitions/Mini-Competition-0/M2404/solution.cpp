// M2404 Not Lonely
// Citizens walk forever on an N x M torus in fixed
// directions.  Pair meetings:
// - U vs D in the same column always meet: same-cell needs
//   2t = dx (mod N), swapping needs 2t = dx - 1 (mod N); one
//   of the two is solvable for every dx (both if N odd).
//   Different columns never meet.  L vs R symmetric (same
//   row).  Same direction never meets.
// - Vertical a vs horizontal b never swap (their step edges
//   differ in different coordinates).  They share a cell
//   iff t = va*(xb - xa) (mod N) and t = vb*(ya - yb)
//   (mod M) are compatible, i.e. with g = gcd(N, M):
//   va*xb + vb*yb = va*xa + vb*ya (mod g), where va = +1
//   for D, -1 for U; vb = +1 for R, -1 for L.
// So: mark U/D citizens in mixed columns, L/R citizens in
// mixed rows, and for each of the 4 direction combinations
// match vertical and horizontal citizens by that key mod g.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N, M;
    int K;
    if (!(cin >> N >> M >> K)) return 0;
    vector<long long> X(K), Y(K);
    vector<char> D(K);
    for (int i = 0; i < K; i++) cin >> X[i] >> Y[i] >> D[i];
    vector<char> marked(K, 0);
    // same-column U/D
    {
        unordered_map<long long, int> mask;
        mask.reserve(K * 2);
        for (int i = 0; i < K; i++) {
            if (D[i] == 'U') mask[Y[i]] |= 1;
            if (D[i] == 'D') mask[Y[i]] |= 2;
        }
        for (int i = 0; i < K; i++) {
            if (D[i] == 'U' || D[i] == 'D') {
                auto it = mask.find(Y[i]);
                if (it != mask.end() && it->second == 3) marked[i] = 1;
            }
        }
    }
    // same-row L/R
    {
        unordered_map<long long, int> mask;
        mask.reserve(K * 2);
        for (int i = 0; i < K; i++) {
            if (D[i] == 'L') mask[X[i]] |= 1;
            if (D[i] == 'R') mask[X[i]] |= 2;
        }
        for (int i = 0; i < K; i++) {
            if (D[i] == 'L' || D[i] == 'R') {
                auto it = mask.find(X[i]);
                if (it != mask.end() && it->second == 3) marked[i] = 1;
            }
        }
    }
    // perpendicular pairs
    long long g = std::gcd(N, M);
    auto modg = [&](long long v) { long long r = v % g; return r < 0 ? r + g : r; };
    const char vdirs[2] = {'U', 'D'};
    const char hdirs[2] = {'L', 'R'};
    for (char vd : vdirs) {
        long long va = (vd == 'D') ? 1 : -1;
        for (char hd : hdirs) {
            long long vb = (hd == 'R') ? 1 : -1;
            unordered_map<long long, int> freqB, freqA;
            freqB.reserve(K * 2); freqA.reserve(K * 2);
            for (int i = 0; i < K; i++) {
                if (D[i] == hd) freqB[modg(va * X[i] + vb * Y[i])]++;
                if (D[i] == vd) freqA[modg(va * X[i] + vb * Y[i])]++;
            }
            for (int i = 0; i < K; i++) {
                if (marked[i]) continue;
                long long key = modg(va * X[i] + vb * Y[i]);
                if (D[i] == vd && freqB.count(key)) marked[i] = 1;
                if (D[i] == hd && freqA.count(key)) marked[i] = 1;
            }
        }
    }
    long long ans = 0;
    for (char c : marked) ans += c;
    cout << ans << "\n";
    return 0;
}
