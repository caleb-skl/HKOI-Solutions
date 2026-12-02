# G251 — Diploma Checker

Source: HKGOI, Local Competitions (https://judge.hkoi.org/task/G251). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

An IB Diploma check. Input is eight lines: six subject grades A_1..A_6 (each 1–7), then the TOK grade X and the EE grade Y (letters A–E). The student fails if X or Y is E, if any subject grade is exactly 1, or if the total score — the six grades plus the core points from the TOK/EE table — is less than 24. Output "Pass" and the total score, or just "Fail".

Core points (rows X, columns Y; the E row and column are failing combinations): A: 3 3 2 2; B: 3 2 2 1; C: 2 2 1 0; D: 2 1 0 0 — the standard IB matrix, maximum 3 points.

## Answer

`solution.cpp` (C++20): a direct implementation of the three fail conditions and the table lookup.

Note: a first research pass mis-transcribed this page wholesale (an HKDSE framing, a table whose first column was all 7s, two extra rules, an F grade). A verbatim cell-by-cell re-read from enlarged screenshots established the spec above; the corrected table matches the statement's worked example ((C, A) = 2) and all three sample explanations ((D, D) = 0, (D, A) = 2, (B, A) = 3).

## Verification

All six samples reproduced (Fail; Pass 28; Fail; Fail; Pass 24; Fail).
