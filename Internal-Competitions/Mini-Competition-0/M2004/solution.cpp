// M2004 Corona and Meetings
// Statements act per attendee-count value, and safety
// depends only on the important values, so meetings are
// independent: an unimportant value a can be deleted iff
// some safe statement's predicate matches it.
// Let G = gcd of the important values.  A "<>" statement
// is safe iff its y divides G; "G <>" deletes every
// unimportant value not divisible by G in one shot.  An
// unimportant value divisible by G needs an "=" statement
// whose x divides a but divides no important value; if
// some such a has no such divisor, impossible.  With no
// important meetings, "1 =" deletes everything.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<int> A(N + 1);
    int amax = 0;
    for (int i = 1; i <= N; i++) { cin >> A[i]; amax = max(amax, A[i]); }
    vector<char> imp(N + 1, 0);
    for (int i = 0; i < M; i++) { int b; cin >> b; imp[b] = 1; }
    if (M == 0) {
        cout << 1 << "\n1 =\n";
        return 0;
    }
    const int VMAX = 1000000;
    int G = 0;
    vector<char> isImpVal(VMAX + 1, 0);
    for (int i = 1; i <= N; i++)
        if (imp[i]) { G = std::gcd(G, A[i]); isImpVal[A[i]] = 1; }
    // dividesSome[x] = 1 iff x divides at least one important value
    vector<char> dividesSome(VMAX + 1, 0);
    for (int x = 1; x <= VMAX; x++)
        for (int m = x; m <= VMAX; m += x)
            if (isImpVal[m]) { dividesSome[x] = 1; break; }
    vector<pair<int, char>> stmts;
    bool needNotEq = false;
    vector<int> restVals;
    vector<char> seenVal(VMAX + 1, 0);
    for (int i = 1; i <= N; i++) {
        if (imp[i]) continue;
        int a = A[i];
        if (a % G != 0) needNotEq = true;
        else if (!seenVal[a]) { seenVal[a] = 1; restVals.push_back(a); }
    }
    if (needNotEq) stmts.push_back({G, '<'});
    // smallest prime factor sieve for divisor enumeration
    vector<int> spf(VMAX + 1, 0);
    for (int i = 2; i <= VMAX; i++) {
        if (!spf[i]) {
            spf[i] = i;
            if ((long long)i * i <= VMAX)
                for (long long j = (long long)i * i; j <= VMAX; j += i)
                    if (!spf[(size_t)j]) spf[(size_t)j] = i;
        }
    }
    spf[1] = 1;
    set<int> usedX;
    for (int a : restVals) {
        int tmp = a;
        vector<pair<int, int>> fac;
        while (tmp > 1) {
            int p = spf[tmp], c = 0;
            while (tmp % p == 0) { tmp /= p; c++; }
            fac.push_back({p, c});
        }
        vector<int> divisors = {1};
        for (auto [p, c] : fac) {
            size_t sz = divisors.size();
            int mul = 1;
            for (int e = 1; e <= c; e++) {
                mul *= p;
                for (size_t i = 0; i < sz; i++) divisors.push_back(divisors[i] * mul);
            }
        }
        int chosen = -1;
        for (int x : divisors)
            if (!dividesSome[x]) { chosen = x; break; }
        if (chosen < 0) {
            cout << "IMPOSSIBLE\n";
            return 0;
        }
        if (usedX.insert(chosen).second) stmts.push_back({chosen, '='});
    }
    cout << stmts.size() << "\n";
    for (auto& [v, op] : stmts) {
        if (op == '<') cout << v << " <>\n";
        else cout << v << " =\n";
    }
    return 0;
}
