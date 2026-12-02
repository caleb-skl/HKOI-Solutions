#include <vector>
#include <utility>
#include <algorithm>
using namespace std;

// T221 Song List
// Songs 1..10^18; genre of song i = leading digit of i. Given required
// counts A_1..A_9 (sum S, 1 <= S <= 10^16), find any segment [l, r] with
// exactly those leading-digit counts, or (-1, -1).
//
// Let 10^m <= S < 10^{m+1}. At scale m the positive integers split into
// blocks B_j = [j*10^m, (j+1)*10^m), j >= 1, each block monochromatic with
// digit lead(j). Any segment with l >= 10^m touches a first block j0
// (taking its last x elements, 1 <= x <= 10^m), then T full blocks, then a
// last block j1 = j0+T+1 (taking its first y elements). Since
// T = (S - x - y)/10^m < 10, we have T <= 9. For boundary digits dL, dR the
// congruences A_g = x*[g=dL] + 10^m F_g + y*[g=dR] force x, y (or x + y
// when dL = dR) and the interior count vector F; it remains to find a
// block index j0 whose next T+2 block digits match (dL, F..., dR), which
// is a finite check over the scale and the offset of j0 inside its digit
// run. Segments with l < 10^m are handled separately: split at 10^m; the
// low part is a suffix of [1, 10^m) determined by the scale/digit of l and
// one "take" parameter, the high part starts at the block boundary 10^m,
// and the digit equations pin down the take (or leave it free in an
// interval). Every candidate is verified with an exact leading-digit
// counting function before being returned.

typedef long long ll;
typedef __int128 i128;
static const ll LIM = (ll)1000000000000000000LL; // 10^18

static ll pow10i(int e) { ll r = 1; while (e-- > 0) r *= 10; return r; }
static int leadDigit(ll j) { while (j >= 10) j /= 10; return (int)j; }

// number of integers in [1, n] with leading digit d
static ll cntLead(int d, ll n) {
    if (n <= 0) return 0;
    i128 total = 0;
    for (ll p = 1; p <= n; ) {
        ll lo = d * p;
        if (lo <= n) {
            ll hi = (d + 1) * p - 1;
            total += (ll)(min(hi, n) - lo + 1);
        }
        if (p > n / 10) break;
        p *= 10;
    }
    return (ll)total;
}

static bool checkWindow(ll l, ll r, const vector<ll>& A) {
    if (l < 1 || r > LIM || l > r) return false;
    for (int d = 1; d <= 9; d++)
        if (cntLead(d, r) - cntLead(d, l - 1) != A[d - 1]) return false;
    return true;
}

pair<long long, long long> find_segment(vector<long long> A) {
    ll S = 0;
    for (ll v : A) S += v;
    if (S <= 0) return {-1, -1};
    // single positive digit: one whole block at a large enough scale
    int posCnt = 0, posDigit = -1;
    for (int d = 1; d <= 9; d++) if (A[d - 1] > 0) { posCnt++; posDigit = d; }
    if (posCnt == 1) {
        int q = 0;
        while (pow10i(q) < S) q++;
        ll l = posDigit * pow10i(q);
        ll r = l + S - 1;
        if (checkWindow(l, r, A)) return {l, r};
        return {-1, -1};
    }
    int m = 0;
    while (pow10i(m + 1) <= S) m++;
    ll P = pow10i(m); // 10^m

    // ---- segments with l >= 10^m: block framework at scale m ----
    for (int dL = 1; dL <= 9; dL++) {
        for (int dR = 1; dR <= 9; dR++) {
            // required residues
            bool bad = false;
            for (int g = 1; g <= 9 && !bad; g++)
                if (g != dL && g != dR && A[g - 1] % P != 0) bad = true;
            if (bad) continue;
            // candidate (x, y, F) patterns
            struct Pat { ll x, y; ll F[10]; };
            vector<Pat> pats;
            if (dL != dR) {
                ll x = A[dL - 1] % P; if (x == 0) x = P;
                ll y = A[dR - 1] % P; if (y == 0) y = P;
                Pat pat; pat.x = x; pat.y = y;
                bool ok = true;
                for (int g = 1; g <= 9; g++) {
                    ll rem = A[g - 1] - (g == dL ? x : 0) - (g == dR ? y : 0);
                    if (rem < 0 || rem % P != 0) { ok = false; break; }
                    pat.F[g] = rem / P;
                }
                if (ok) pats.push_back(pat);
            } else {
                ll r0 = A[dL - 1] % P;
                for (ll sum : {r0, r0 + P, r0 + 2 * P}) {
                    if (sum < 2 || sum > 2 * P) continue;
                    if (A[dL - 1] < sum) continue;
                    Pat pat;
                    ll y = max(1LL, sum - P); // minimise y (hence r)
                    pat.x = sum - y; pat.y = y;
                    bool ok = true;
                    for (int g = 1; g <= 9; g++) {
                        ll rem = A[g - 1] - (g == dL ? sum : 0);
                        if (rem < 0 || rem % P != 0) { ok = false; break; }
                        pat.F[g] = rem / P;
                    }
                    if (ok) pats.push_back(pat);
                }
            }
            for (const Pat& pat : pats) {
                ll T = 0;
                for (int g = 1; g <= 9; g++) T += pat.F[g];
                if (T > 9) continue;
                // find block index j0: enumerate scale t0 and offset back
                for (int t0 = 0; t0 <= 18; t0++) {
                    i128 runEnd = (i128)(dL + 1) * pow10i(min(t0, 18)) - 1;
                    if (t0 >= 19) break;
                    // pow10i(18) fits in ll; guard t0 where (dL+1)*10^t0 overflows window
                    for (ll back = 0; back <= T + 2; back++) {
                        i128 j0i = runEnd - back;
                        if (j0i < 1 || j0i >= LIM) continue;
                        ll j0 = (ll)j0i;
                        if (leadDigit(j0) != dL) continue;
                        // simulate block digits
                        ll Fneed[10];
                        for (int g = 1; g <= 9; g++) Fneed[g] = pat.F[g];
                        bool ok = true;
                        for (ll s = 1; s <= T; s++) {
                            int dg = leadDigit(j0 + s);
                            if (--Fneed[dg] < 0) { ok = false; break; }
                        }
                        if (!ok) continue;
                        if (leadDigit(j0 + T + 1) != dR) continue;
                        i128 li = (i128)(j0 + 1) * P - pat.x;
                        i128 ri = (i128)(j0 + T + 1) * P + pat.y - 1;
                        if (li < 1 || ri > LIM) continue;
                        ll l = (ll)li, r = (ll)ri;
                        if (checkWindow(l, r, A)) return {l, r};
                    }
                }
            }
        }
    }

    // ---- segments with l < 10^m: split at 10^m ----
    if (m >= 1) {
        ll Pm = P; // 10^m
        for (int t = 0; t < m; t++) {
            ll Pt = pow10i(t);
            for (int d = 1; d <= 9; d++) {
                // base(t,d): counts of [(d+1)*10^t, 10^m)
                ll base[10] = {0};
                for (int g = d + 1; g <= 9; g++) base[g] += Pt;
                for (int s = t + 1; s < m; s++)
                    for (int g = 1; g <= 9; g++) base[g] += pow10i(s);
                ll C0 = S - Pm + (ll)((i128)(d + 1) * Pt); // L' = C0 - take
                for (int q = 0; q <= 9; q++) {
                    // Wq: counts of full blocks j=1..q at scale m
                    ll Wq[10] = {0};
                    for (int j = 1; j <= q; j++) Wq[leadDigit(j)] += Pm;
                    int leadR = leadDigit(q + 1);
                    if (d != leadR) {
                        ll take = A[d - 1] - base[d] - Wq[d];
                        if (take < 1 || take > Pt) continue;
                        ll Lp = C0 - take;
                        if (Lp < (ll)((i128)q * Pm) || Lp >= (ll)((i128)(q + 1) * Pm)) continue;
                        ll l = (ll)((i128)(d + 1) * Pt) - take;
                        ll r = l + S - 1;
                        if (checkWindow(l, r, A)) return {l, r};
                    } else {
                        bool ok = true;
                        for (int g = 1; g <= 9 && ok; g++) {
                            ll need = base[g] + Wq[g] + (g == d ? (C0 - (ll)((i128)q * Pm)) : 0);
                            if (A[g - 1] != need) ok = false;
                        }
                        if (!ok) continue;
                        // take in [1, 10^t] and Lp = C0 - take in [q*Pm, (q+1)*Pm)
                        ll takeLo = max(1LL, C0 - (ll)((i128)(q + 1) * Pm) + 1);
                        ll takeHi = min(Pt, C0 - (ll)((i128)q * Pm));
                        if (takeLo > takeHi) continue;
                        ll take = takeLo;
                        ll l = (ll)((i128)(d + 1) * Pt) - take;
                        ll r = l + S - 1;
                        if (checkWindow(l, r, A)) return {l, r};
                    }
                }
            }
        }
    }
    return {-1, -1};
}
