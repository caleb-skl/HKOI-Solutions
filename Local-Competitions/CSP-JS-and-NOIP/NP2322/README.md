# NP2322 — 三值邏輯 (tribool)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2322). Time limit 1.000 s, memory 512 MB. File I/O: read from tribool.in, write to tribool.out. This task only accepts C++14 on the judge. (The problem statement is © China Computer Federation.)

## Problem

Kleene three-valued logic: values T, F, U with ¬T = F, ¬F = T, ¬U = U. A program of m statements (x_i ← v for a constant v, x_i ← x_j, or x_i ← ¬x_j) runs in order on n variables. Choose initial values so that after the program every variable's final value equals its initial value, minimising the number of variables that start as U. A valid assignment is guaranteed to exist. Up to t ≤ 6 test cases, n, m ≤ 10⁵ each; the input starts with c (the test-point number) and t.

Sample answers: 0, 3, 1.

## Answer

`solution.cpp` (C++17). Simulate the program symbolically: every variable always holds either a constant or ±(some initial variable), so after all statements each final value has one of those two forms, giving constraints on the initial assignment: init_i = c (constant form), or init_i = ±init_j (signed equality). A union-find with parity collects the signed equalities into components. Within a component: a T/F pin (from a constant constraint, transported through parities) determines every value — 0 U's; conflicting T/F pins or an odd negation cycle or a U pin force the whole component to U (x = ¬x and x = U propagate through ± edges); a component with no pins can be assigned T/F consistently — 0 U's. The answer is the total size of the forced-U components.

## Verification

Sample reproduces (0, 3, 1). 150 random small programs (n ≤ 5) against brute force over all 3ⁿ initial assignments: 0 mismatches.
