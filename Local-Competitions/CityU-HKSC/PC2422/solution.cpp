#include <bits/stdc++.h>
using namespace std;

// PC2422: the brother stays at lamppost 1 until time t0,
// then walks on [1, N] moving +-1 per step (from 1 the
// first step is forced to 2). A clue (P, Q) constrains t0:
//  - P = 1: feasible iff t0 >= Q (still waiting) or
//    t0 <= Q with t0 = Q (mod 2) (walked out and back:
//    position parity at time Q is 1 + (Q - t0), and pairs
//    of steps can be wasted by bouncing anywhere).
//  - P > 1: needs t0 < Q, distance Q - t0 >= P - 1 and
//    parity Q - t0 = P - 1 (mod 2), i.e. t0 <= Q - P + 1
//    and t0 = Q - P + 1 (mod 2).
// State: from P > 1 clues, an upper bound U and a parity
// pi; from P = 1 clues, the largest even time maxE and
// largest odd time maxO. Writing Qmax for the largest
// P = 1 clue time and Qopp for the largest P = 1 clue time
// of the opposite parity, the P = 1 clues together allow
// exactly: t >= Qmax (any parity), or Qopp < t < Qmax with
// t = Qmax (mod 2). Intersecting with t <= U, t = pi
// (mod 2) gives min / max; no P > 1 clue means max = inf.
// Emptiness is checked after every clue and latches "bad".

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N;
    int M;
    if (!(cin >> N >> M)) return 0;
    bool bad = false;
    bool hasU = false;
    long long U = 0;
    int pi = 0;
    long long maxE = -1, maxO = -1;  // -1 = none
    auto p1state = [&]() -> tuple<bool, long long, long long> {
        // returns (has, Qmax, Qopp) with Qopp = -1 if none
        if (maxE < 0 && maxO < 0) return {false, -1, -1};
        long long qmax = max(maxE, maxO);
        long long qopp = (qmax == maxE) ? maxO : maxE;
        return {true, qmax, qopp};
    };
    auto existsFeasible = [&]() -> bool {
        if (!hasU) return true;  // [Qmax, inf) always works
        auto [has1, qmax, qopp] = p1state();
        // upper region: t in [max(qmax,0), U], t = pi (mod 2)
        long long lo = has1 ? qmax : 0;
        if (lo <= U) {
            long long t = lo + ((pi - (int)(lo & 1) + 2) % 2);
            if (t <= U) return true;
        }
        // lower region: t in (qopp, qmax), t = qmax = pi (mod 2)
        if (has1 && (pi == (int)(qmax & 1))) {
            long long t = qopp + 1;  // qopp has opposite parity to qmax (or is -1)
            if ((t & 1) != (qmax & 1)) t++;
            if (t < qmax && t <= U && t >= 0) return true;
        }
        return false;
    };
    auto queryMin = [&]() -> long long {
        auto [has1, qmax, qopp] = p1state();
        if (!hasU) {
            if (!has1) return 0;
            if (qopp >= 0) return qopp + 1;
            return qmax & 1;
        }
        long long best = LLONG_MAX;
        if (has1 && pi == (int)(qmax & 1)) {
            long long t = qopp + 1;
            if ((t & 1) != (qmax & 1)) t++;
            if (t < qmax && t <= U) best = min(best, t);
        }
        long long lo = has1 ? qmax : 0;
        long long t = lo + ((pi - (int)(lo & 1) + 2) % 2);
        if (t <= U) best = min(best, t);
        return best;
    };
    auto queryMax = [&]() -> long long {  // only called when hasU
        auto [has1, qmax, qopp] = p1state();
        long long best = LLONG_MIN;
        long long lo = has1 ? qmax : 0;
        if (lo <= U) {
            long long t = U - (((int)(U & 1) - pi + 2) % 2);
            if (t >= lo) best = max(best, t);
        }
        if (has1 && pi == (int)(qmax & 1)) {
            long long t = qmax - 1;
            if ((t & 1) != pi) t--;
            if (t > qopp && t >= 0) best = max(best, t);
        }
        return best;
    };
    for (int i = 0; i < M; i++) {
        string op;
        cin >> op;
        if (op == "clue") {
            long long P, Q;
            cin >> P >> Q;
            if (bad) continue;
            if (P == 1) {
                if (Q & 1) maxO = max(maxO, Q);
                else maxE = max(maxE, Q);
            } else {
                long long u = Q - P + 1;
                if (u < 0) { bad = true; continue; }
                int par = (int)(u & 1);
                if (!hasU) { hasU = true; U = u; pi = par; }
                else {
                    if (par != pi) { bad = true; continue; }
                    U = min(U, u);
                }
            }
            if (!existsFeasible()) bad = true;
        } else if (op == "min") {
            if (bad) cout << "bad\n";
            else cout << queryMin() << "\n";
        } else if (op == "max") {
            if (bad) cout << "bad\n";
            else if (!hasU) cout << "inf\n";
            else cout << queryMax() << "\n";
        }
    }
    return 0;
}
