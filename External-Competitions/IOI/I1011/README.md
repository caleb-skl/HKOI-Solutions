# I1011 - Cluedo

Source: HKOI Judge — IOI 2003 "Cluedo" (External Competitions / IOI). Time limit 2.000 s; memory limit 1 GB.

## Problem

This is a grader (function) task. A murder was committed by one of 6 murderers, in one of 10 locations, with one of 6 weapons. Implement the procedure `Solve()`, which repeatedly calls the grader's `Theory(M, L, W)`. Theory returns 0 if the theory (M, L, W) is exactly right; otherwise it returns 1, 2 or 3, naming one component that is wrong (murderer, location or weapon). If several components are wrong, Jack names one of them arbitrarily — possibly adversarially, and not necessarily deterministically. Solve must return once Theory has returned 0. Calls with M outside 1..6, L outside 1..10 or W outside 1..6 are forbidden. At most 21 calls are allowed per test (20 in subtask 2, worth 70 of the 100 points).

Example from the page: if the answer is (2, 3, 4), then Theory(3, 3, 3) might return 1 or 3 (only the location is right), and Theory(2, 3, 4) returns 0.

## Answer

See `solution.py`: `Solve(Theory)` keeps a current guess, initially (1, 1, 1). A non-zero answer certifies that the named component's current value is wrong, so that component advances to its next untried value. Every call except the last eliminates exactly one of the 5 + 9 + 5 = 19 wrong values, so the correct theory is always reached within 20 calls — the subtask 2 limit — no matter how adversarially Jack chooses among the wrong components. Verified exhaustively: all 360 answers against three adversary strategies, worst case exactly 20 calls.

---
Statement summary based on the HKOI Judge task page. Copyright IOI 2003 organizer. Task used under fair use as a license was not specified.
