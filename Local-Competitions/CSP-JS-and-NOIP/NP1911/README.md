# NP1911 — 格雷碼 (Gray Code)

Source: CSP-J/S & NOIP (Local Competitions), via the HKOI Online Judge (https://judge.hkoi.org/task/NP1911). Time limit 1.000 s, memory limit 256 MB. (The problem statement is © China Computer Federation.)

## Problem

For the `n`-bit reflected Gray code (numbered from 0; consecutive codes differ in exactly one bit), given `n` and `k`, output the `k`-th code as an `n`-bit binary string. Constraints: `1 ≤ n ≤ 64`, `0 ≤ k < 2^n`.

Input is read from `code.in` (one line: `n k`); output goes to `code.out`.

### Samples

- `2 3` → `10` (the 2-bit order is 00, 01, 11, 10).
- `3 5` → `111` (the 3-bit order is 000, 001, 011, 010, 110, 111, 101, 100).
- `44 1145141919810` → `00011000111111010000001001001000000001100011`.

## Answer

`solution.cpp` (C++17, file I/O via `freopen` on `code.in` / `code.out`). The `k`-th reflected Gray code is `g = k ^ (k >> 1)`. Since `k` can be as large as `2^64 − 1`, it is parsed into an `unsigned __int128` before applying the formula, and `g` is printed as exactly `n` bits.

## Verification

All three samples reproduce exactly, including the 44-bit sample.
