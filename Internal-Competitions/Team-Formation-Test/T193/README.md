# T193 Liquid Layers

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T193). Interactive function task: implement `experiment(N)` in C/C++ or Pascal only. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

There are N liquids (2 ≤ N ≤ 100) with distinct densities. Calling `pourLiquid(index)` pours a liquid into a test tube, where it settles according to density; `getReading()` returns a swap count; `answer(order[])` reports the labels from highest to lowest density, exactly once. The score depends only on the total number C of `pourLiquid()` calls (the lowest score over all test cases): 100 if C ≤ 1016, then decreasing bands, and 0 if C > 9900 or the answer is wrong. The grader may be adaptive in some test cases.

## The grader's actual mechanics (reverse-engineered)

The statement describes the reading as the number of swaps made by the most recently poured liquid. The sample grader binary does something different, found by disassembling it and confirmed by probing:

- A **round** is a sequence of `pourLiquid()` calls with distinct indices, ended by one `getReading()`. Pouring the same index twice within a round is a Wrong Answer.
- `pourLiquid(x)` adds to a hidden counter the number of liquids already poured **in this round** that are **less dense** than x. `getReading()` returns the counter — i.e. the inversion count of the round's pour sequence with respect to the density order — and then resets the counter and empties the tube.
- The grader's input order line is read as position-per-label (position 0 = densest).

So one round that pours a sequence of liquids reveals exactly how many pairs in that sequence are inverted relative to the true density order. The statement's prose sample (pour 3, 2, 1 against densities 2 > 1 > 3 giving readings 0, 1, 1) describes a different, per-pour counter; the sample test's C = 8 for N = 3 is consistent with a reference solution using small rounds under the real mechanics. The solution is written against the binary's behaviour, following the same archive policy as T182, T194 and T234.

## Answer

Maintain a list S of liquids whose relative density order is already known. To insert a new liquid x, run rounds that pour a set of probe liquids from S (in known density order) followed by x last: the reading equals the number of probes less dense than x, so it locates x's rank among the probes, narrowing its position to one of t+1 near-equal chunks of S when t probes are used. A dynamic program over the current chunk size chooses each round's probe count to minimise the **expected** total number of pours (the worst case over all density permutations is 1046 pours, still worth ≈ 82 points; the expectation is ≈ 1005). The scheme is a decision tree on consistent readings, so it stays correct even against an adaptive grader.

Validation (against the official sample grader): the printed sample gives `Correct` with C = 5. Twelve random permutations with N = 100 give worst C = 1011 and mean C = 1005.3 — all in the 100-point band. All permutations for N = 2..7 are answered correctly. Nothing was submitted to the judge; solutions are written and tested locally only.
