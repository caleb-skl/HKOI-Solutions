# NP2201 — 乘方 (pow)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2201). Time limit 1.000 s, memory 512 MB. File I/O: read from pow.in, write to pow.out. This task only accepts C++14 on the judge. (The problem statement is © China Computer Federation.)

## Problem

Given positive integers a, b (both ≤ 10⁹), output a^b if it does not exceed 10⁹, otherwise output −1.

Samples: 10 9 → 1000000000; 23333 66666 → −1.

## Answer

`solution.cpp` (C++17). Binary exponentiation with every multiplication capped at 10⁹ + 1 (computed in `__int128`), so overflow is detected early without big integers.

## Verification

Both samples reproduce. 200 random (a, b) pairs against exact Python exponentiation with the same cap: 0 mismatches.
