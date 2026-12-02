// M2112 Annoying Advertisements
//
// N monsters have powers P_i; you start with power P_0. Each monster
// may be fought at most once, in any order. Fighting a monster of
// power P: if your power >= P you win and gain P; otherwise you lose
// and your power drops to max(0, power - P). Maximise the final power.
//
// Losing is never useful: it strictly lowers your power and consumes
// the monster, and a lower power can never unlock a fight that a
// higher power could not also win. Winning only adds power. So an
// optimal play never loses, and the only question is which monsters
// can be beaten in some all-win order.
//
// Sort the powers ascending and take every monster that is beatable
// when reached (cur >= P_i, then cur += P_i). This computes the
// closure of beatable monsters, which is order-independent: if some
// valid order beats a set S, induction on that order shows every
// member of S is taken by the greedy scan (when the greedy reaches a
// member of S, its current power is at least the power the valid
// order had at that point, since the greedy has already collected a
// superset of the previously beaten monsters). Hence the answer is
// P_0 plus the sum of the closure. O(N log N); int64 throughout,
// since the total can reach about 8e14.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    long long cur;
    if (!(cin >> N >> cur)) return 0;
    vector<long long> p(N);
    for (int i = 0; i < N; i++) cin >> p[i];

    sort(p.begin(), p.end());
    for (long long x : p) {
        if (cur >= x) cur += x;
        else break;  // ascending: nothing later is beatable either
    }
    cout << cur << '\n';
    return 0;
}
