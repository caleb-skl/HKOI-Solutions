# M1412 Short Island

Source: [HKOI Online Judge — M1412](https://judge.hkoi.org/task/M1412) · Standard I/O.

## Problem

n people stand in a queue; each has a unique id 1..n, which is also their height rank (id 1 is shortest). In each round, every person looks to his right: if the person he faces is shorter, he buys that person a beer, and anyone who drinks leaves the queue before the next round. In other words, in each round everyone whose current left neighbour is taller leaves, simultaneously. Given the ids from left to right, output for each id (in order 1..n) the round in which that person leaves, or 0 if he never leaves. (n ≤ 10^5.)

## Answer

[solution.cpp](solution.cpp). For position i, let j be the previous greater element (nearest position to the left with a larger id). Everyone strictly between j and i is shorter than i, so none of them can ever eliminate i; i is eliminated exactly one round after the last of them has left — by j or by whoever then stands to the left — and if someone in between never leaves, neither does i:

round(i) = 1 + max{ round(k) : j < k < i } (empty maximum = 0), and round(i) = "never" iff i has no previous greater element or the maximum is "never".

A decreasing stack maintains these segment maxima in O(n) total: each stack entry stores the maximum leaving round over its segment.

Validated exhaustively against round-by-round simulation on all 46,233 permutations with n ≤ 8, plus 200 random permutations up to n = 30 (0 mismatches). Samples: → 1 1 0 0 1 1 2 0 and → 0 0 0 0.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
