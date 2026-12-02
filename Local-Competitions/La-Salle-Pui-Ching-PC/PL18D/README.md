# PL18D — Differentiation

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL18D). Time limit 1.000 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

Differentiate a polynomial in x given as a string in strict format: no spaces, no leading plus, terms in strictly decreasing degree, no zero terms, coefficient 1 or −1 written without the 1, the exponent written directly after x (no caret) and omitted for degree 1, the constant term omitted if zero unless the whole polynomial is zero. Maximum degree 99, coefficients in [−99, 99] excluding 0, string length ≤ 100. Output the derivative in exactly the same format.

Samples: 4x5-x2 → 20x4-2x; -6x+3 → -6; 5 → 0; -3x3+5x2-7x+4 → -9x2+10x-7.

## Answer

`solution.cpp` (C++17). Parse each term (optional sign, optional coefficient digits — absent means 1 — optional x with optional exponent digits — absent means 1; otherwise a constant), map c·x^e to (c·e)·x^{e−1}, drop the constants, and re-emit with the same conventions: sign handling with no leading plus, coefficient magnitude printed unless it is 1 on an x-term, exponent printed only when ≥ 2, a resulting constant always printed in full, and "0" when nothing remains.

## Verification

All four samples reproduce, plus hand-checked edge cases: x → 1, -x → -1, x2 → 2x, 99x99 → 9801x98, -5 → 0, x-1 → 1, 2x → 2, -x99 → -99x98, 10x10-10x → 100x9-10, 3x2+2x+1 → 6x+2, -99 → 0, x99-x98 → 99x98-98x97.
