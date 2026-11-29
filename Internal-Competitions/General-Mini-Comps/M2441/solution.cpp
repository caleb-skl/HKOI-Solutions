#include <bits/stdc++.h>
using namespace std;

// M2441 String Matching Task Pro Max. S and T change only at their
// right ends (append a character, or delete the last character).
// For each position p in S let L[p] = lcp(S[p..], T). Position p is
// an occurrence of T in S iff L[p] = |T|. L is maintained under all
// four operations by touching only a few positions:
//  - Append to T: only positions with L[p] = |T| can gain, namely
//    those whose next character in S equals the appended one.
//  - Delete from T: L[p] = min(L[p], |T|); only the top bucket is
//    capped into the next one down.
//  - Append to S: only "exhausted" positions (whose whole suffix
//    is a prefix of T — exactly the border chain of the longest
//    T-prefix that is a suffix of S) can gain, plus the new
//    position itself.
//  - Delete from S: only exhausted positions lose 1, plus the
//    removed last position.
// Positions sit in buckets by L value with O(1) moves, so the
// answer after each operation is the size of bucket |T|. The
// "link" (longest prefix of T that is a suffix of S) is kept as a
// stack of KMP automaton states, one per prefix of S; a T operation
// makes the stack stale, and the next S operation rebuilds it with
// one scan of S (rolling hashes of S and T keep the T-append link
// update itself O(1)). Worst-case cost per operation is
// O(|bucket |T||) for T operations, O(border chain) for S
// operations, plus an O(|S|) rescan when S is edited after T has
// changed — linear on highly periodic strings, fast otherwise.

const long long MOD1 = 1000000007LL, MOD2 = 1000000009LL, BASE = 911382LL;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M, Q;
    if (!(cin >> N >> M >> Q)) return 0;
    string S, T;
    cin >> S >> T;
    int maxLen = N + M + Q + 5;
    vector<long long> pow1(maxLen), pow2(maxLen);
    pow1[0] = pow2[0] = 1;
    for (int i = 1; i < maxLen; i++) {
        pow1[i] = pow1[i - 1] * BASE % MOD1;
        pow2[i] = pow2[i - 1] * BASE % MOD2;
    }
    vector<long long> hS1 = {0}, hS2 = {0}, hT1 = {0}, hT2 = {0};
    for (char ch : S) {
        hS1.push_back((hS1.back() * BASE + (ch - 'a' + 1)) % MOD1);
        hS2.push_back((hS2.back() * BASE + (ch - 'a' + 1)) % MOD2);
    }
    for (char ch : T) {
        hT1.push_back((hT1.back() * BASE + (ch - 'a' + 1)) % MOD1);
        hT2.push_back((hT2.back() * BASE + (ch - 'a' + 1)) % MOD2);
    }
    auto getHash = [&](const vector<long long> &h, const vector<long long> &pw, long long mod, int l, int r) {
        long long v = h[r] - h[l] * pw[r - l] % mod;
        return v < 0 ? v + mod : v;
    };

    int n = N, m = M;
    vector<int> Lpos(maxLen, 0), posIdx(maxLen, 0);
    vector<vector<int>> bkt(M + Q + 5);
    auto addPos = [&](int p, int b) {
        posIdx[p] = (int)bkt[b].size();
        bkt[b].push_back(p);
        Lpos[p] = b;
    };
    function<void(int)> removePos = [&](int p) {
        int b = Lpos[p];
        auto &vec = bkt[b];
        int i = posIdx[p];
        int last = vec.back();
        vec[i] = last; posIdx[last] = i;
        vec.pop_back();
    };
    auto movePos = [&](int p, int b) { removePos(p); addPos(p, b); };

    // initial L via Z-algorithm on T + '#' + S
    {
        string comb = T + '#' + S;
        int L0 = (int)comb.size();
        vector<int> z(L0, 0);
        int l = 0, r = 0;
        for (int i = 1; i < L0; i++) {
            if (i < r) z[i] = min(r - i, z[i - l]);
            while (i + z[i] < L0 && comb[z[i]] == comb[i + z[i]]) z[i]++;
            if (i + z[i] > r) { l = i; r = i + z[i]; }
        }
        int off = M + 1;
        for (int p = 0; p < n; p++) addPos(p, min(z[off + p], m));
    }
    // prefix function of T (stack, one entry per prefix)
    vector<int> pi;
    pi.reserve(M + Q + 1);
    for (int i = 0; i < m; i++) {
        if (i == 0) { pi.push_back(0); continue; }
        int k = pi[i - 1];
        while (k > 0 && T[k] != T[i]) k = pi[k - 1];
        if (T[k] == T[i]) k++;
        pi.push_back(k);
    }
    // KMP automaton state stack over prefixes of S (for the current T)
    vector<int> stStack;
    stStack.reserve(N + Q + 1);
    long long tVersion = 0, stackVersion = -1;
    auto automatonStep = [&](int state, char ch) {
        while (state > 0 && (state >= m || T[state] != ch)) state = pi[state - 1];
        if (state < m && T[state] == ch) state++;
        return state;
    };
    function<void()> rebuildStack = [&]() {
        stStack.clear();
        int state = 0;
        for (char ch : S) {
            state = automatonStep(state, ch);
            stStack.push_back(state);
        }
        stackVersion = tVersion;
    };
    rebuildStack();
    int link = stStack.empty() ? 0 : stStack.back();
    auto ensureLink = [&]() {
        if (stackVersion != tVersion) {
            rebuildStack();
            link = stStack.empty() ? 0 : stStack.back();
        }
    };

    cout << bkt[m].size() << "\n";
    for (int i = 0; i < Q; i++) {
        int type; cin >> type;
        if (type == 1) {
            char c; cin >> c;
            ensureLink();
            int nold = n;
            int linkNew = 0;
            bool found = false;
            int lp = link;
            while (true) {
                if (lp < m && T[lp] == c) {
                    if (!found) { linkNew = lp + 1; found = true; }
                    if (lp >= 1) {
                        int p = nold - lp;
                        movePos(p, lp + 1);
                    }
                }
                if (lp == 0) break;
                lp = pi[lp - 1];
            }
            int p = nold;
            int Lv = (T[0] == c) ? 1 : 0;
            addPos(p, Lv);
            S.push_back(c);
            hS1.push_back((hS1.back() * BASE + (c - 'a' + 1)) % MOD1);
            hS2.push_back((hS2.back() * BASE + (c - 'a' + 1)) % MOD2);
            n++;
            stStack.push_back(linkNew);
            link = linkNew;
        } else if (type == 2) {
            char c; cin >> c;
            int mold = m;
            vector<int> snap = bkt[mold];
            for (int p : snap) {
                if (Lpos[p] != mold) continue;
                if (p + mold < n && S[p + mold] == c) movePos(p, mold + 1);
            }
            int newpi = 0;
            if (mold > 0) {
                int k = pi[mold - 1];
                while (k > 0 && T[k] != c) k = pi[k - 1];
                if (T[k] == c) k++;
                newpi = k;
            }
            T.push_back(c);
            pi.push_back(newpi);
            hT1.push_back((hT1.back() * BASE + (c - 'a' + 1)) % MOD1);
            hT2.push_back((hT2.back() * BASE + (c - 'a' + 1)) % MOD2);
            m++;
            tVersion++;
            if (m <= n) {
                long long a1 = getHash(hS1, pow1, MOD1, n - m, n), b1 = getHash(hT1, pow1, MOD1, 0, m);
                long long a2 = getHash(hS2, pow2, MOD2, n - m, n), b2 = getHash(hT2, pow2, MOD2, 0, m);
                if (a1 == b1 && a2 == b2) link = m;
            }
        } else if (type == 3) {
            ensureLink();
            int nold = n;
            int plast = nold - 1;
            removePos(plast);
            int lp = link;
            while (lp >= 2) {
                int p = nold - lp;
                movePos(p, lp - 1);
                lp = pi[lp - 1];
            }
            S.pop_back();
            hS1.pop_back(); hS2.pop_back();
            n--;
            stStack.pop_back();
            link = stStack.empty() ? 0 : stStack.back();
        } else { // type 4
            int mold = m;
            vector<int> snap = bkt[mold];
            for (int p : snap) {
                if (Lpos[p] != mold) continue;
                movePos(p, mold - 1);
            }
            // fix link with the OLD pi before popping: walk down the
            // border chain of link until it fits the new T
            while (link > mold - 1) link = pi[link - 1];
            T.pop_back();
            pi.pop_back();
            hT1.pop_back(); hT2.pop_back();
            m--;
            tVersion++;
        }
        cout << bkt[m].size() << "\n";
    }
    return 0;
}
