# PC2521 Fix the Brackets

Source: CityU-HKSC group, PC2521. (The problem statement is © Hong Kong Olympiad in Informatics Organizing Committee, CC BY-SA 4.0.)
Problem page: https://judge.hkoi.org/task/PC2521 — standard I/O. Limits: 1 s, 256 MB.

## Problem

$S$ (odd length, $< 2 \times 10^5$) was obtained by deleting exactly one character from a balanced bracket sequence. Insert exactly one `(` or `)` anywhere to obtain a balanced sequence; any valid answer is accepted, and one is guaranteed to exist.

Samples: `()(())(` → `()(())()`; `())()` → e.g. `()()()` (this solution outputs `(())()`, also valid).

## Answer

If `#(` exceeds `#)` by one, the deleted character was a `)`: every prefix of $S$ then has balance $\ge 0$ (prefixes before the deletion match the original balanced sequence; prefixes after it are one higher), so appending `)` at the end balances $S$. Symmetrically, if `#)` exceeds `#(` by one, every prefix of $S$ has balance $\ge -1$, so prepending `(` balances it.

Verification: on 200 random balanced strings with one random character deleted, the output was always balanced and exactly the input with one character inserted.
