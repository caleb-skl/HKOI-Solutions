# NP2113 — 回文 (palin)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2113). Time limit 1.000 s, memory 512 MB. File I/O: read from palin.in, write to palin.out. (The problem statement is © China Computer Federation.)

## Problem

Each of 1…n occurs exactly twice in a sequence a of length 2n. Repeatedly take the leftmost or rightmost remaining element and append it to b. Decide whether b can be a palindrome, and if so output the lexicographically smallest string of L/R operations; otherwise output −1. Up to 100 test cases with Σn ≤ 5×10⁵.

## Answer

`solution.cpp` (C++17). The first n picks must take exactly one copy of each value (the other copies form the mirrored second half), and the second half is then forced: the remaining copies must be taken in the reverse order of the first half. That mirror phase is feasible if and only if the twin positions, in the order they were added during the first half, each lie outside the current [min, max] range of the previous twins — so that each twin is at an end of the remaining interval when its turn comes.

The first half is built greedily: fix the first pick (try L, then R); at each step, among the ends that are not pending twins and whose twin would expand the range, take the one whose twin expands the range least (ties prefer L, for lexicographic minimality); expanding non-minimally first can trap a twin inside the range and dead-end the process. The mirror phase is then simulated directly.

## Verification

Both samples reproduce (LRRLLRRRRL; −1). The greedy was validated against brute-force enumeration of all operation strings: 720 random cases with n ≤ 7 (comparing the exact lexicographically smallest string), and the compiled solution re-checked on 200 further random cases — 0 mismatches. Σn = 5×10⁵ runs in 0.08 s.
