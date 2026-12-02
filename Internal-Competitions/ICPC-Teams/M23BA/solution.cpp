// M23BA Adjacent Checkers (interactive / function task, C++20)
// A move places a checker on an empty cell whose neighbours are
// also empty; the placed checker and its two neighbours then
// become unplayable, splitting the remaining playable cells into
// independent intervals. A maximal playable interval of length L
// is therefore a subgame with Grundy number
//   g(0) = 0,
//   g(L) = mex { g(max(0, p-2)) XOR g(max(0, L-p-1)) : p = 1..L }
// (playing at relative position p leaves lengths p-2 and L-p-1).
// The first player wins iff g(N) != 0; play then follows the
// standard Sprague-Grundy strategy: always move to a position
// whose interval Grundy XOR is 0.
#include <bits/stdc++.h>
using namespace std;

int place_checker(int x);

namespace {

vector<int> grundy;

int gval(int len) { return len <= 0 ? 0 : grundy[len]; }

void computeGrundy(int n) {
    grundy.assign(n + 1, 0);
    vector<int> seen;
    for (int L = 1; L <= n; L++) {
        seen.assign(2 * L + 5, 0);
        for (int p = 1; p <= L; p++) {
            int v = gval(max(0, p - 2)) ^ gval(max(0, L - p - 1));
            if (v < (int)seen.size()) seen[v] = 1;
        }
        int m = 0;
        while (m < (int)seen.size() && seen[m]) m++;
        grundy[L] = m;
    }
}

}  // namespace

bool adjacent_checkers(int N) {
    computeGrundy(N);
    if (grundy[N] == 0) return false;  // first player loses: no calls
    // Playable intervals [l, r] (1-indexed, inclusive).
    map<int,int> segs;
    segs[1] = N;
    auto applyMove = [&](int x) {
        auto it = segs.upper_bound(x);
        if (it == segs.begin()) return;
        --it;
        int l = it->first, r = it->second;
        if (x < l || x > r) return;
        segs.erase(it);
        if (l <= x - 2) segs[l] = x - 2;
        if (x + 2 <= r) segs[x + 2] = r;
    };
    auto totalXor = [&]() {
        int x = 0;
        for (auto &kv : segs) x ^= gval(kv.second - kv.first + 1);
        return x;
    };
    while (true) {
        int G = totalXor();
        int move = -1;
        for (auto &kv : segs) {
            int l = kv.first, r = kv.second;
            int len = r - l + 1;
            int target = G ^ gval(len);
            for (int x = l; x <= r && move == -1; x++) {
                int left = max(0, (x - 2) - l + 1);
                int right = max(0, r - (x + 2) + 1);
                if ((gval(left) ^ gval(right)) == target) move = x;
            }
            if (move != -1) break;
        }
        if (move == -1) {
            // No winning move (should not happen from a nonzero
            // position); fall back to any legal move.
            if (segs.empty()) return true;
            move = segs.begin()->first;
        }
        int reply = place_checker(move);
        applyMove(move);
        if (reply == -1) return true;
        applyMove(reply);
    }
}
