# S241 — Mirror Horror

Source: HKOI (Senior), Local Competitions — https://judge.hkoi.org/task/S241 (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

People sit at the even/even cells of a (2N+1) × (2M+1) room; every other cell is empty or a mirror block. Some people have a fixed facing direction (`^ v < >`), the rest are `?`. A person is uncomfortable if someone in the same row or column faces directly back at them (any distance — people in between do not block the view), or if a mirror lies in the same row or column in the direction they face. Assign directions to the `?` people so that everyone is comfortable, or report Impossible.

## Answer

In each row of people, eye contact happens exactly when a right-facing person stands left of a left-facing person. So a row is safe iff there is a threshold t: everyone facing left is at a position ≤ t and everyone facing right is at a position > t. Symmetrically each column of people has a threshold s for up/down. Introduce boolean variables A_{i,j} = [t_i ≥ j] for the person in row i at position j, and B_{j,i} = [s_j ≥ i], with monotonicity clauses A_{i,j} → A_{i,j−1} and B_{j,i} → B_{j,i−1}.

For one person, facing direction d is forbidden if a mirror lies that way. A = 1 makes the horizontal candidate "left" and A = 0 makes it "right"; B = 1 makes the vertical candidate "up" and B = 0 "down". If the set H of A-values whose horizontal candidate is forbidden and the set V of B-values whose vertical candidate is forbidden are both singletons {a}, {b}, the person imposes the 2-CNF clause (A ≠ a ∨ B ≠ b); if H = {0, 1} the person must face vertically, giving a unit clause on B (or impossibility when V = {0, 1} too), and symmetrically for V = {0, 1}. A person with a fixed direction forces a unit clause on A or B (and is impossible if that direction faces a mirror). The whole instance is therefore a 2-SAT problem with 2NM variables, solved with Kosaraju's algorithm on CSR implication graphs; the assignment then reads off each person's direction (horizontal candidate unless it faces a mirror, in which case the clause guarantees the vertical candidate is safe).

Verified on all five samples and on 300 random small instances against exhaustive search, including validation of the produced arrangements.
