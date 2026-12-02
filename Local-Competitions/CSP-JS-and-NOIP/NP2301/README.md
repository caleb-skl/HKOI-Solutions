# NP2301 — 小蘋果 (apple)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2301). Time limit 1.000 s, memory 512 MB. File I/O: read from apple.in, write to apple.out. This task only accepts C++14 on the judge. (The problem statement is © China Computer Federation.)

## Problem

n ≤ 10⁹ apples stand in a row, numbered 1 to n. Each day, starting from the leftmost remaining apple, every third apple is taken (positions 1, 4, 7, … of the current row), and the remaining apples close up in their original order. Output the number of days needed to take all apples, and the day on which apple n is taken.

Sample: n = 8 → 5 5.

## Answer

`solution.cpp` (C++17). Total days: iterate m → m − ⌈m/3⌉ until 0 (O(log n) steps). For apple n, track its current position p: while p ≢ 1 (mod 3) it survives the day and moves to p − ⌊(p+1)/3⌋ (the taken positions before it are exactly those ≡ 1 mod 3); the day count when p ≡ 1 (mod 3) is the answer. Both loops are O(log n).

## Verification

Sample reproduces (5 5). All n from 1 to 300 against a direct simulation of the process: 0 mismatches.
