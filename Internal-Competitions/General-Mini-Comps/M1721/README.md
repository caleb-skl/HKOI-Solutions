# M1721 Bus Fare II

Source: [HKOI Online Judge — M1721](https://judge.hkoi.org/task/M1721) · Standard I/O, 1.0 s, 256 MB.

## Problem

A bus route has N stops; the distance between stops i and i+1 is d_i, and a passenger riding from stop i to stop j pays √(distance travelled). Staff recorded only the counts: a_i passengers board at stop i and b_i alight at stop i (the data is guaranteed to come from a valid assignment). Find the minimum and maximum possible total fare over all assignments consistent with the counts. Constraints: 2 ≤ N ≤ 10^6, 1 ≤ d_i ≤ 10^4, 0 ≤ a_i, b_i ≤ 10^4. Answers are accepted with absolute/relative error ≤ 10^-6.

## Samples

```
4 / d = 1 1 1 / a = 1 1 0 0 / b = 0 0 1 1 -> 2.73205080 2.82842712
5 / d = 1 1 1 1 / a = 3 2 4 8 0 / b = 0 2 3 4 8 -> 17.414213562373 17.414213562373
```

## Answer

[solution.cpp](solution.cpp) — The fare is a concave function (square root) of the trip length. For two trips with i < i′ and j < j′, the crossed pairing (i→j′, i′→j) and the uncrossed pairing (i→j, i′→j′) have the same total length, and concavity gives crossed ≤ uncrossed; swapping pairings preserves the segment loads, so repeated swapping shows the maximum total is attained by the FIFO (queue) matching and the minimum by the LIFO (stack) matching. Both matchings are simulated with aggregated (stop, count) batches in O(N) — at each stop, passengers alight before new ones board — accumulating fares in long double. Verified against both samples and against exhaustive enumeration of all matchings on 531 random small valid flows.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
