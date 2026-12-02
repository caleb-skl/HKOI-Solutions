# S001 — Equal Sum

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S001). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Given K (0 < K ≤ 10000) and two sets of positive integers (each with up to 30 elements, each element < 256), find a subset of each set summing to K, and print the two subsets (elements separated by one space). Any solution is acceptable.

## Answer

`solution.cpp` (C++20). Per set, a DP over elements × sums 0..K records reachability; walking the table back recovers one subset, printed in input order. The statement specifies no output for the no-solution case (its bounds also make K > 7650 unreachable); the solver prints two empty lines then — test data presumably always admits a solution.

## Verification

The sample is reproduced exactly (1 2 7 / 2 8). 150 random instances: emitted subsets are verified to sum to K and to be sub-multisets of the inputs, and are empty exactly when brute force finds no subset.
