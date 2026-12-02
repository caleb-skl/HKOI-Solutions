// M25AG Lucky Red Packets
// Distribute N (even, N >= 2M) into M positive integer amounts whose
// last digit is never 1,3,4,5,7,9; maximise the number of amounts
// ending in 2, 6 or 8 ("lucky"). Every other allowed amount ends in
// 0 and is at least 10; a lucky amount with digit d is at least d.
//
// For exactly k lucky packets the minimum total is
//   V(k) = 10M - 8k + w(k),
// where w(k) is the cheapest way to fix the digit sum modulo 10:
// digits are 2 plus (4 for a 6, 6 for an 8), so with
// R = (N - 2k) mod 10 in {0,2,4,6,8} the cheapest extra is
// w = 0, 12, 4, 6, 8 respectively (R=2 needs two 8s, R=8 two 6s,
// so k >= 2 for those; for k = 1, R in {2,8} is impossible).
// V(k+1) - V(k) is always 0, -10 or -20 (the residues cycle
// 0 -> 8 -> 6 -> 4 -> 2 as k grows), so V is non-increasing and
// feasibility is monotone in k: if all M packets lucky is feasible
// it is optimal, and if it is not, no smaller k is feasible either
// (the only exception is M = 1 falling back to a single 0-ending
// packet when N % 10 == 0). Distributing the remaining multiple of
// 10 arbitrarily preserves all last digits.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N, M;
    if (!(cin >> N >> M)) return 0;
    if (N % 2 != 0 || N < 2 * M || M < 1) { cout << -1 << "\n"; return 0; }
    long long E = N - 2 * M;              // slack over the all-2s baseline
    long long R = ((N - 2 * M) % 10 + 10) % 10;
    long long w;
    bool ok = true;
    if (R == 0) w = 0;
    else if (R == 4) w = 4;
    else if (R == 6) w = 6;
    else if (R == 8) { w = 8; if (M < 2) ok = false; }
    else /* R == 2 */ { w = 12; if (M < 2) ok = false; }
    if (ok && w <= E) {
        cout << M << "\n";
    } else if (M == 1 && N % 10 == 0) {
        cout << 0 << "\n";               // single packet of N, ends in 0
    } else {
        cout << -1 << "\n";
    }
    return 0;
}
