# S002 Magic Triangle

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S002). Time limit 1.000 s, memory 64 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A triangle has $N$ levels ($1 \le N \le 5$); level $K$ has $K$ nodes, $M = N(N+1)/2$ nodes in total. The nodes must hold the integers $1..M$, each exactly once, and every node above the bottom level must equal the absolute difference of its two children. Some values are prefilled (0 = unknown); output any valid completion in the same triangular layout.

Sample: `3 / 0 / 4 3 / 6 2 0` → apex 1, bottom row `6 2 5`.

## Answer

The bottom row determines the whole triangle bottom-up, so the search backtracks over the bottom row (respecting prefilled bottom cells) and propagates: any node whose two children are known is forced, and is checked at once against its prefilled value and against the values already used. The statement does not say what to output when no completion exists; the program then prints nothing.

Verification: the sample produces a valid completion; 24 random solvable instances ($N = 2, 3, 4$, generated from random valid triangles with cells blanked) all produce outputs passing an independent validator (permutation of $1..M$, difference rule, prefilled cells respected).
