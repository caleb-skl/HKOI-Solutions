# S071 — Storage Centre

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S071). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Place a storage centre at integer coordinates inside an N×M kingdom (N, M up to 10⁹) minimising the Manhattan distance to the farthest of K ruins (K up to 100,000). Output any optimal location.

## Answer

`solution.cpp` (C++20). With u = x + y and v = x − y, Manhattan distance equals max(|Δu|, |Δv|), so the problem is an L∞ 1-centre in (u, v) space, with u ≡ v (mod 2) and (u, v) in the rectangle [2, N+M] × [1−M, N−1]. The radius R = max(⌈(maxU − minU)/2⌉, ⌈(maxV − minV)/2⌉) is tried first, then R+1 and R+2 (parity or the box can block every centre at radius R); the first feasible (u, v) is converted back to (x, y).

## Verification

The sample location (5, 4) is produced. 300 random small kingdoms: the emitted point always lies in the box and its farthest-ruin distance equals the brute-force optimum.
