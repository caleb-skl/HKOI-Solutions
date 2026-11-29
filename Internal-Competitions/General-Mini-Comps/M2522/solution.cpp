#include <bits/stdc++.h>
using namespace std;

// Two Circular Shifts (plain I/O variant).
// A left circular shift of [l, r] moves the element at l rightwards to
// position r, shifting the block in between one step left. So the task is:
// move at most two elements, each strictly rightwards (relative to the
// elements that never move), minimising the inversion count.
//
// Equivalent model: choose the moved elements x and y; deleting them from
// the permutation leaves a base sequence whose relative order never
// changes. x must be reinserted at a gap at or after its original gap in
// the base (it only moves right), and likewise for y. If x lands in an
// earlier gap than y, the pair (x, y) contributes [x > y]; if later,
// [y > x]; in the same gap they can be ordered increasingly, contributing
// 0. The inversion contribution of x against the base, as its gap moves
// right past a base element z, changes by +1 if z > x and -1 if z < x,
// so each element's contribution is a walk over the gaps. Trying all
// ordered pairs (x, y) with an O(N) scan each gives an O(N^3) algorithm.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> A(N);
    for (int i = 0; i < N; i++) cin >> A[i];
    vector<int> pos(N + 1);
    for (int i = 0; i < N; i++) pos[A[i]] = i;
    // inv[v]: inversions involving value v in the original permutation
    vector<long long> inv(N + 1, 0);
    vector<int> bit(N + 2, 0);
    auto bitAdd = [&](int i, int d) { for (; i <= N; i += i & (-i)) bit[i] += d; };
    auto bitSum = [&](int i) { int s = 0; for (; i > 0; i -= i & (-i)) s += bit[i]; return s; };
    long long inv0 = 0;
    for (int i = 0; i < N; i++) {
        int v = A[i];
        long long greaterBefore = i - bitSum(v);
        long long smallerAfter = (v - 1) - bitSum(v - 1);
        inv[v] = greaterBefore + smallerAfter;
        inv0 += greaterBefore;
        bitAdd(v, 1);
    }
    long long answer = inv0;
    vector<int> base;
    base.reserve(max(0, N - 2));
    vector<long long> Wx(N), Wy(N);
    // one move
    for (int x = 1; x <= N; x++) {
        long long w = x - 1; // gap 0: x before everything
        long long best = LLONG_MAX;
        int g = 0;
        // walk gaps over base = original minus {x}
        // record gap values in order; legal gaps are >= pos[x]
        long long cur = w;
        if (pos[x] <= 0) best = min(best, cur);
        for (int i = 0; i < N; i++) {
            int z = A[i];
            if (z == x) continue;
            cur += (z > x) ? 1 : -1;
            g++;
            if (g >= pos[x]) best = min(best, cur);
        }
        answer = min(answer, inv0 - inv[x] + best);
    }
    // two moves
    for (int x = 1; x <= N; x++) {
        for (int y = 1; y <= N; y++) {
            if (y == x) continue;
            long long pairInv = ( (pos[x] < pos[y] && x > y) || (pos[y] < pos[x] && y > x) ) ? 1 : 0;
            long long invBase = inv0 - inv[x] - inv[y] + pairInv;
            int bx = pos[x] - (pos[y] < pos[x] ? 1 : 0);
            int by = pos[y] - (pos[x] < pos[y] ? 1 : 0);
            int G = N - 2; // gaps 0..N-2 in base of length N-2
            long long wx = (x - 1) - (y < x ? 1 : 0);
            long long wy = (y - 1) - (x < y ? 1 : 0);
            Wx[0] = wx; Wy[0] = wy;
            int g = 0;
            for (int i = 0; i < N; i++) {
                int z = A[i];
                if (z == x || z == y) continue;
                wx += (z > x) ? 1 : -1;
                wy += (z > y) ? 1 : -1;
                g++;
                Wx[g] = wx; Wy[g] = wy;
            }
            long long best = LLONG_MAX;
            int start = max(bx, by);
            for (int gg = start; gg <= G; gg++) best = min(best, Wx[gg] + Wy[gg]); // same gap, coupling 0
            // px < py: add [x > y]
            long long runMin = LLONG_MAX;
            for (int py = 0; py <= G; py++) {
                if (py >= by && runMin != LLONG_MAX) best = min(best, runMin + Wy[py] + (x > y ? 1 : 0));
                if (py >= bx) runMin = min(runMin, Wx[py]);
            }
            // px > py: add [y > x]
            runMin = LLONG_MAX;
            for (int py = G; py >= 0; py--) {
                if (py >= by && runMin != LLONG_MAX) best = min(best, runMin + Wy[py] + (y > x ? 1 : 0));
                if (py >= bx) runMin = min(runMin, Wx[py]);
            }
            answer = min(answer, invBase + best);
        }
    }
    cout << answer << "\n";
    return 0;
}
