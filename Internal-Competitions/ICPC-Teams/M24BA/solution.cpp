// M24BA Astonishing Range Query
// f(i) counts the index-subsequences of the decimal string of i
// whose first digit is not '0' and whose value lies in [X, Y].
// We need S = sum_{i=L}^{R} f(i) mod 1e9+7, where L, R, X, Y have
// up to 500 digits. Write F(B) = sum_{i=1}^{B} f(i); the answer is
// F(R) - F(L-1). F(B) counts pairs (i, t) with i <= B and t a
// subsequence of str(i) with X <= t <= Y, computed by a digit DP
// over the digits of B: at each position we choose the digit of i
// (tight/started flags) and optionally append it to t. The state
// keeps t's length (capped at 501, since |X|, |Y| <= 500) and the
// lexicographic comparisons of t against X and Y, which together
// with the length decide X <= t <= Y at the end (t has no leading
// zero, so its length is its digit count).
#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007LL;
const int CAP = 501;  // tLen bucket meaning ">= 501"

static string Bs, Xs, Ys;
static int nB, nX, nY;
static vector<int> Bd, Xd, Yd;
static long long memo[505][2][2][505][3][3];
static bool vis[505][2][2][505][3][3];

static long long dfs(int pos, bool tight, bool started, int tLen, int lexX, int lexY) {
    if (pos == nB) {
        if (tLen == 0) return 0;
        bool geX = (tLen > nX) || (tLen == nX && lexX >= 0);
        bool leY = (tLen < nY) || (tLen == nY && lexY <= 0);
        return (geX && leY) ? 1 : 0;
    }
    // Memoise tight states too: within one F(B) computation the
    // remaining bound digits are fixed, so (pos, tight, started,
    // tLen, lexX, lexY) fully determines the subproblem. (The
    // skip/take branching makes tight states numerous, so the usual
    // "never memoise tight" rule would be exponential here.)
    if (vis[pos][tight][started][tLen][lexX + 1][lexY + 1])
        return memo[pos][tight][started][tLen][lexX + 1][lexY + 1];
    int lim = tight ? Bd[pos] : 9;
    long long ans = 0;
    for (int d = 0; d <= lim; d++) {
        bool started2 = started || d > 0;
        bool tight2 = tight && (d == lim && d == Bd[pos]);
        // skip this digit for t
        ans += dfs(pos + 1, tight2, started2, tLen, lexX, lexY);
        // take this digit as the next digit of t
        if (started2 && (tLen > 0 || d > 0)) {
            int tLen2 = min(tLen + 1, CAP);
            int lexX2 = 0, lexY2 = 0;
            if (tLen < nX) {
                if (lexX != 0) lexX2 = lexX;
                else lexX2 = (d > Xd[tLen]) ? 1 : (d < Xd[tLen] ? -1 : 0);
            }
            if (tLen < nY) {
                if (lexY != 0) lexY2 = lexY;
                else lexY2 = (d > Yd[tLen]) ? 1 : (d < Yd[tLen] ? -1 : 0);
            }
            ans += dfs(pos + 1, tight2, started2, tLen2, lexX2, lexY2);
        }
        if (ans >= (1LL << 62)) ans %= MOD;
    }
    ans %= MOD;
    vis[pos][tight][started][tLen][lexX + 1][lexY + 1] = true;
    memo[pos][tight][started][tLen][lexX + 1][lexY + 1] = ans;
    return ans;
}

static long long F(const string &B) {
    if (B == "0") return 0;
    Bs = B;
    nB = (int)B.size();
    Bd.assign(nB, 0);
    for (int i = 0; i < nB; i++) Bd[i] = B[i] - '0';
    memset(vis, 0, sizeof(vis));
    return dfs(0, true, false, 0, 0, 0);
}

static string decOne(string s) {
    int i = (int)s.size() - 1;
    while (i >= 0 && s[i] == '0') { s[i] = '9'; i--; }
    s[i]--;
    int p = 0;
    while (p + 1 < (int)s.size() && s[p] == '0') p++;
    return s.substr(p);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string L, R, X, Y;
    if (!(cin >> L >> R >> X >> Y)) return 0;
    Xs = X; Ys = Y;
    nX = (int)X.size(); nY = (int)Y.size();
    Xd.assign(nX, 0); Yd.assign(nY, 0);
    for (int i = 0; i < nX; i++) Xd[i] = X[i] - '0';
    for (int i = 0; i < nY; i++) Yd[i] = Y[i] - '0';
    long long ans = (F(R) - F(decOne(L)) + MOD) % MOD;
    cout << ans << "\n";
    return 0;
}
