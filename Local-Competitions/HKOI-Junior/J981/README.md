# J981 Simultaneous Equations

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J981). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Solve ax + by = c, dx + ey = f with integer coefficients in [−2000, 2000]. Print the unique solution "x y" (the statement guarantees x and y are integers in that case), or "no solution" / "many solutions" as appropriate.

## Answer

Cramer's rule when the determinant ae − bd is non-zero. When it is zero: if all four coefficients a, b, d, e are zero, the constants decide (both zero → many solutions, otherwise none); otherwise the system has infinitely many solutions exactly when the triples (a, b, c) and (d, e, f) are proportional, tested by the remaining minors af = cd and bf = ce — any other zero-determinant case is inconsistent.

Validation: the sample reproduces; 200 constructed systems with known integer solutions and 300 determinant-zero constructions (proportional consistent/inconsistent, zero rows) all agree with a fraction-based rank analysis. Nothing was submitted to the judge; solutions are written and tested locally only.
