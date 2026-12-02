// M25DF Game Addict
// State just after a round: (s, tau) = stamina and recovery-timer
// value. The first round is always playable (X <= N) and leaves the
// distinguished state (N - X, 0). One round-step: advance G seconds
// (the timer completes m = floor((tau + G) / R) recoveries, +Y
// stamina each, a recovery at the round's instant processed first);
// if s + m*Y >= N the stamina refills to full during the gap and
// the step ends back in state (N - X, 0) -- a return to the start
// state, hence a cycle and infinitely many rounds. Otherwise, if
// s + m*Y < X the next round cannot start; else s := s + m*Y - X
// and tau := (tau + G) mod R.
//
// The tau-orbit from 0 has period L = R / gcd(G, R); over one
// period the total recovery count is G / gcd(G, R), so the
// per-period stamina change is D = Y*(G/g) - X*(R/g), g = gcd(G, R).
// Simulate the first period step by step: a refill means the answer
// is -1, a failure gives the count. If the period completes with
// D >= 0 the process never fails afterwards (with D = 0 the start
// state repeats; with D > 0 the checks only rise and a refill is
// eventually forced), so the answer is -1. If D < 0, no refill can
// occur after the first period (all checks only fall); whole
// periods are then skipped by division and only the failing period
// is simulated step by step.
#include <bits/stdc++.h>
using namespace std;
using int64 = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int64 N, X, G, Y, R;
        cin >> N >> X >> G >> Y >> R;
        int64 g = std::gcd(G, R);
        int64 L = R / g;                       // tau period, in rounds
        vector<int64> m(L);
        {
            int64 tau = 0;
            for (int64 i = 0; i < L; i++) {
                m[i] = (tau + G) / R;
                tau = (tau + G) % R;
            }
        }
        int64 D = Y * (G / g) - X * L;         // stamina change per period
        int64 s0 = N - X;                      // state after round 1
        // pref[i] = (check value at step i of a period) - (period start s)
        vector<int64> pref(L);
        int64 minPref = 0;
        {
            int64 acc = 0;
            for (int64 i = 0; i < L; i++) {
                pref[i] = acc + m[i] * Y;
                acc += m[i] * Y - X;
                if (i == 0 || pref[i] < minPref) minPref = pref[i];
            }
        }
        int64 answer = -2;
        int64 rounds = 1;                      // round 1 played
        int64 s = s0;
        bool decided = false;
        // Period 0, step by step.
        for (int64 i = 0; i < L; i++) {
            int64 raw = s + m[i] * Y;
            if (raw >= N) { answer = -1; decided = true; break; }
            if (raw < X) { answer = rounds; decided = true; break; }
            s = raw - X;
            rounds++;
        }
        if (!decided) {
            if (D >= 0) {
                answer = -1;
            } else {
                int64 d = -D;
                // Period j (j >= 1) starts at s0 - j*d and is fully
                // playable iff s0 - j*d + minPref >= X. Skip the
                // fully playable ones after period 0.
                int64 jmax = (s0 + minPref - X) / d;   // largest fully playable period index
                int64 failPeriod = jmax + 1;           // first failing period (>= 1)
                s = s0 - failPeriod * d;
                rounds = 1 + failPeriod * L;
                for (int64 i = 0; i < L; i++) {
                    int64 raw = s + m[i] * Y;
                    if (raw >= N) { answer = -1; break; }  // unreachable for D < 0; safety
                    if (raw < X) { answer = rounds; break; }
                    s = raw - X;
                    rounds++;
                }
                if (answer == -2) answer = rounds;         // unreachable; safety
            }
        }
        cout << answer << "\n";
    }
    return 0;
}
