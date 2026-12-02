# NP2401 — 撲克牌 (poker)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2401). Time limit 1.000 s, memory 512 MB. File I/O: read from poker.in, write to poker.out. (The problem statement is © China Computer Federation.)

## Problem

Xiao P holds n ≤ 52 playing cards (4 suits D/C/H/S × 13 ranks A, 2–9, T, J, Q, K; duplicates possible). Xiao S has unlimited copies of every card. Find the minimum number of further cards to borrow from S so that a complete deck (all 52 distinct suit–rank combinations) can be formed.

Samples: (SA) → 51; (DQ, H3, DQ, DT) → 49. A third sample is file-only (a complete deck; answer 0 per its explanation).

## Answer

`solution.cpp` (C++17). The cards already held contribute exactly their distinct count toward the deck, and every missing combination must be borrowed: answer = 52 − #distinct cards. Count distinct strings with a set.

## Verification

Both inline samples reproduce (51, 49).
