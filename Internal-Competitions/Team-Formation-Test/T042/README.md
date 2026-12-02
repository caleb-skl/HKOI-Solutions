# T042 Game of Life IV

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T042). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A display shows a number in 1..N (N ≤ 2²¹ − 1), starting at 1 and changing every millisecond by a fixed function f given as input. Output the number shown at millisecond M + 1 (M ≤ 2³¹ − 1), i.e. f^M(1). Time limit 5 s, memory limit 10 MB.

Sample: N = 4, M = 7, f = (2, 3, 4, 2) → 2.

## Answer

The 10 MB memory limit rules out binary lifting (31 arrays) and a visited-step array alongside f (another 8 MB). Instead f is stored once as int32 and the cycle on the walk from 1 is found with Floyd's tortoise-and-hare in O(1) extra memory, giving the pre-period μ and cycle length λ; the answer is the node at step M if M ≤ μ, else at step μ + (M − μ) mod λ.

Validation: the sample reproduces, and 200 random small functions match naive iteration. Nothing was submitted to the judge; solutions are written and tested locally only.
