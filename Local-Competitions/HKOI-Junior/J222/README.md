# J222 Spicy Ramen

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J222). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A new product's spiciness x ranges over the integers 0…R. Of N + M surveyed customers, N are satisfied iff x ≥ A_i and M are satisfied iff x ≤ B_i. Count the values of x satisfying at least K customers. N, M ≤ 2×10⁵, R ≤ 10⁹.

## Answer

The satisfied count f(x) = #{A_i ≤ x} + #{B_i ≥ x} is a step function that only changes at the A_i values (+1) and just after the B_i values (−1 at B_i + 1). Sweeping the sorted events and summing the lengths of the segments where f(x) ≥ K gives the answer in O((N + M) log(N + M)).

Validation: all three samples reproduce, and 150 random small cases agree with direct per-x counting. Nothing was submitted to the judge; solutions are written and tested locally only.
