# T124 Debug!

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T124). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Interactive (procedure-based; C/C++/C/Pascal only). On a 200 × 200 grid a bug moves along a fixed simple cycle of length L ≥ 2000, one cell per second, after having completed at least one full cycle before the search starts. Implement findBug(L) (L = −1 if the length is unknown), which calls the judge's search(x, y): the i-th call searches a cell at the i-th second, after the bug's move that second. It returns 0 if the bug is caught there, t > 0 if the bug last visited that cell t seconds ago, and −1 if the cell is not on the cycle. findBug must terminate exactly when a search returns 0. Scoring is by total time T: subtask 1 (45 points; L given, cycle fixed) gives full marks for T ≤ 3200; subtask 2 (55 points; L unknown, adversarial) gives full marks for T ≤ 2800, then 40 up to 3200, 15 up to 10000, 5 up to 40000. Time limit 10 s, memory 256 MB. The page has no sample.

## Answer

A search of an on-cycle cell at second s returning t reveals that cell's visit-time residue class: it is visited exactly at the seconds congruent to s − t modulo L. The bug at second s + 1 is therefore on the cell whose class is (s + 1) mod L. The solver probes cells in a shuffled order, recording each on-cycle cell's class; whenever the class due next second belongs to a recorded cell it searches that cell and catches the bug, and otherwise it keeps probing — each new phase learned shrinks the expected remaining wait to about L / (number of known phases).

When L = −1 it is learned first. Phases are recorded as exact offsets from a reference visit, and the recorded cell whose last visit is oldest is re-probed every few dozen seconds (fresh probes in between may replace it by an even older cell). Between consecutive probes of that cell (gap < 2000 ≤ L) at most one visit can occur, so the first time its answer fails to grow by exactly the gap, L = (previous answer + gap) − answer exactly; all offsets then convert to residue classes modulo L and interception proceeds as above.

Validation: against a local mock judge (Hamiltonian snake cycles of lengths 2020, 5050 and 40000 at various offsets and starting phases, with the exact return-value semantics), the solver caught the bug in 97–249 searches with L given, and in 319–1420 searches with L unknown — inside the full-mark thresholds of both subtasks (3200 and 2800) in every tested configuration, including the extreme L = 40000. Nothing was submitted to the judge; solutions are written and tested locally only.
