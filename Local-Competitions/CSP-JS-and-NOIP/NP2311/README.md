# NP2311 — 密碼鎖 (lock)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2311). Time limit 1.000 s, memory 512 MB. File I/O: read from lock.in, write to lock.out. This task only accepts C++14 on the judge. (The problem statement is © China Computer Federation.)

## Problem

A lock has 5 dials, each a digit 0–9 cyclically. One "turn" changes either a single dial by a non-zero amount (mod 10), or two adjacent dials by the same non-zero amount. Given n ≤ 8 recorded states, none of which is the correct password, count the passwords from which **every** recorded state can be produced by exactly one turn.

Sample: n = 1, state 0 0 1 1 5 → 81 (45 passwords via a one-dial turn, 36 via a two-dial turn).

## Answer

`solution.cpp` (C++17). Enumerate the 81 one-turn preimages of the first state (5 dials × 9 amounts + 4 adjacent pairs × 9 amounts, subtracting the turn). A candidate password P is valid iff for every recorded state S, the difference S − P (mod 10) is a legal turn: exactly one non-zero entry, or exactly two adjacent equal non-zero entries.

## Verification

Sample reproduces (81). 12 random instances (n ≤ 4) against brute force over all 10⁵ passwords: 0 mismatches.
