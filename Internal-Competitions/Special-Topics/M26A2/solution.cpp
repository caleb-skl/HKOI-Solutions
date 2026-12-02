// M26A2 Square or Rectangle?
// Function task: implement am_i_square(N) using queries
// inside_shape(X, Y) (1-indexed, row first). The hidden shape
// is an axis-aligned square or non-square rectangle covering
// at least 4% of the N x N grid (N = 100 in tests).
// Strategy: probe a lattice with spacing 25 (enough for the
// >= 25% subtask); if nothing is found, probe a spacing-4
// lattice (any side of a >= 4% shape is at least 4 cells, so
// some lattice point lands inside). From an inside cell,
// binary-search the four boundaries on its row and column
// and compare height with width. Worst case about 650
// queries, within the subtask-2 limit of 10000.
#include <bits/stdc++.h>
using namespace std;

bool inside_shape(int X, int Y);  // provided by the grader

static int queries_used;

static bool ask(int x, int y) {
    queries_used++;
    return inside_shape(x, y);
}

// First position >= lo and <= p with inside == false along a
// monotone run, given inside(p) is true; returns p+1's
// boundary index (the last inside position).
static int boundary_right(int row, int colIn, int N) {
    int lo = colIn, hi = N + 1;  // inside(lo) true, inside(hi) false (virtual)
    while (hi - lo > 1) {
        int mid = (lo + hi) / 2;
        if (ask(row, mid)) lo = mid; else hi = mid;
    }
    return lo;
}
static int boundary_left(int row, int colIn, int N) {
    int lo = 0, hi = colIn;     // inside(lo) false (virtual), inside(hi) true
    while (hi - lo > 1) {
        int mid = (lo + hi) / 2;
        if (ask(row, mid)) hi = mid; else lo = mid;
    }
    return hi;
}
static int boundary_down(int col, int rowIn, int N) {
    int lo = rowIn, hi = N + 1;
    while (hi - lo > 1) {
        int mid = (lo + hi) / 2;
        if (ask(mid, col)) lo = mid; else hi = mid;
    }
    return lo;
}
static int boundary_up(int col, int rowIn, int N) {
    int lo = 0, hi = rowIn;
    while (hi - lo > 1) {
        int mid = (lo + hi) / 2;
        if (ask(mid, col)) hi = mid; else lo = mid;
    }
    return hi;
}

bool am_i_square(int N) {
    queries_used = 0;
    int px = -1, py = -1;
    for (int spacing : {25, 4}) {
        if (px != -1) break;
        for (int x = spacing; x <= N && px == -1; x += spacing)
            for (int y = spacing; y <= N && px == -1; y += spacing)
                if (ask(x, y)) { px = x; py = y; }
    }
    int left = boundary_left(px, py, N);
    int right = boundary_right(px, py, N);
    int up = boundary_up(py, px, N);
    int down = boundary_down(py, px, N);
    int width = right - left + 1;
    int height = down - up + 1;
    return width == height;
}
