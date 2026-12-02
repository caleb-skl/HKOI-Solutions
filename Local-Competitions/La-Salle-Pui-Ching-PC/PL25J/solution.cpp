#include <bits/stdc++.h>
using namespace std;

// PL25J Jumping Game.
// Platform i occupies blocks [l_i, r_i], middle m_i; jump i
// lands on platform i with length at most K_i (positions are
// block coordinates; the start block is position 0).
// need_i = leftmost position on platform i from which the
// game can still be completed (backward pass).
// Forward pass: Q(v) = maximum position reachable on the
// current platform with score >= v (and position >= need).
// Q is a non-increasing step function of v, stored as
// breakpoints (v_j, pos_j) with v increasing, pos strictly
// decreasing; a lazy offset implements the +K shift of all
// positions. Per platform: cap positions at r_i, drop those
// below need_i, and raise a prefix to m_i when the middle is
// landable (the "take" transition). Breakpoints only merge,
// so the whole pass is O(N log N).

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<long long> A(N + 2), D(N + 2), K(N + 2);
    for (int i = 1; i <= N; i++) cin >> A[i];
    for (int i = 1; i <= N; i++) cin >> D[i];
    for (int i = 1; i <= N; i++) cin >> K[i];
    vector<long long> l(N + 2), r(N + 2), m(N + 2);
    long long pos = 0;
    for (int i = 1; i <= N; i++) {
        l[i] = pos + D[i] + 1;
        r[i] = l[i] + A[i] - 1;
        m[i] = l[i] + (A[i] - 1) / 2;
        pos = r[i];
    }
    vector<long long> need(N + 3, 0);
    need[N] = l[N];
    for (int i = N - 1; i >= 1; i--) need[i] = max(l[i], need[i + 1] - K[i + 1]);

    // breakpoints: vs strictly increasing (vs[0] = 0), stored
    // positions ps strictly decreasing; actual pos = ps[j] + add.
    vector<long long> vs{0}, ps{0};
    long long add = 0, Vmax = 0;
    for (int i = 1; i <= N; i++) {
        if (need[i] > r[i]) { cout << -1 << "\n"; return 0; }
        // --- take feasibility from the pre-shift structure
        long long T = m[i] - K[i];
        long long vstar = -1;
        if (m[i] >= need[i]) {
            // last breakpoint with actual pos >= T
            int lo = 0, hi = (int)vs.size() - 1, ans = -1;
            while (lo <= hi) {
                int mid = (lo + hi) / 2;
                if (ps[mid] + add >= T) { ans = mid; lo = mid + 1; }
                else hi = mid - 1;
            }
            if (ans >= 0) vstar = (ans + 1 < (int)vs.size()) ? vs[ans + 1] - 1 : Vmax;
        }
        // --- shift and cap at r_i
        add += K[i];
        long long capBase = r[i] - add;  // stored value for actual r_i
        if (ps[0] > capBase) {
            // prefix of breakpoints exceeds the cap: merge them
            int first = 0;  // first index with ps <= capBase
            int lo = 0, hi = (int)vs.size() - 1, ans = (int)vs.size();
            while (lo <= hi) {
                int mid = (lo + hi) / 2;
                if (ps[mid] <= capBase) { ans = mid; hi = mid - 1; }
                else lo = mid + 1;
            }
            first = ans;
            vector<long long> nvs, nps;
            nvs.push_back(0); nps.push_back(capBase);
            for (int j = first; j < (int)vs.size(); j++) {
                if (ps[j] == capBase) continue;  // merged into the cap plateau
                nvs.push_back(vs[j]); nps.push_back(ps[j]);
            }
            vs.swap(nvs); ps.swap(nps);
        }
        // --- drop positions below need_i (a suffix)
        long long needBase = need[i] - add;
        int d = (int)vs.size();  // first dropped index
        {
            int lo = 0, hi = (int)vs.size() - 1, ans = (int)vs.size();
            while (lo <= hi) {
                int mid = (lo + hi) / 2;
                if (ps[mid] < needBase) { ans = mid; hi = mid - 1; }
                else lo = mid + 1;
            }
            d = ans;
        }
        if (d == 0) { cout << -1 << "\n"; return 0; }
        if (d < (int)vs.size()) {
            Vmax = vs[d] - 1;
            vs.resize(d); ps.resize(d);
        }
        // --- take: raise Q(v) to at least m_i for v <= vstar + 1
        if (vstar >= 0) {
            long long Vlim = vstar + 1;
            long long mBase = m[i] - add;
            // first index with actual pos < m_i
            int a = (int)vs.size();
            {
                int lo = 0, hi = (int)vs.size() - 1, ans = (int)vs.size();
                while (lo <= hi) {
                    int mid = (lo + hi) / 2;
                    if (ps[mid] < mBase) { ans = mid; hi = mid - 1; }
                    else lo = mid + 1;
                }
                a = ans;
            }
            // last index with vs <= min(Vlim, Vmax)
            long long vcap = min(Vlim, Vmax);
            int b = -1;
            {
                int lo = 0, hi = (int)vs.size() - 1, ans = -1;
                while (lo <= hi) {
                    int mid = (lo + hi) / 2;
                    if (vs[mid] <= vcap) { ans = mid; lo = mid + 1; }
                    else hi = mid - 1;
                }
                b = ans;
            }
            if (a <= b) {
                // merge breakpoints [a..b] into one at (vs[a], m_i),
                // unless the previous breakpoint already equals m_i
                bool prevEq = (a > 0 && ps[a - 1] == mBase);
                vector<long long> nvs, nps;
                for (int j = 0; j < a; j++) { nvs.push_back(vs[j]); nps.push_back(ps[j]); }
                if (!prevEq) { nvs.push_back(vs[a]); nps.push_back(mBase); }
                for (int j = b + 1; j < (int)vs.size(); j++) { nvs.push_back(vs[j]); nps.push_back(ps[j]); }
                vs.swap(nvs); ps.swap(nps);
            }
            if (Vlim > Vmax) {
                // new top score at position m_i: if the last
                // breakpoint already sits at m_i its range just
                // extends; otherwise append.
                if (!(ps.back() == mBase)) {
                    vs.push_back(Vlim); ps.push_back(mBase);
                }
                Vmax = Vlim;
            }
        }
    }
    cout << Vmax << "\n";
    return 0;
}
