# M0413 Ambiguous Code

Source: [HKOI Online Judge — M0413](https://judge.hkoi.org/task/M0413) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

Given N codewords (1 ≤ N ≤ 50, distinct non-empty bit strings of length ≤ 50), find the shortest bit string that has two different segmentations into codewords. Print its length and the string (any shortest one), or a single `0` if no ambiguous message exists.

Samples: codewords 0110, 00, 111, 001100, 110 → `9` / `001100110` (= 001100+110 and 00+110+0110); all eight 3-bit strings → `0`.

## Answer

[solution.cpp](solution.cpp). Sardinas–Patterson dangling-suffix search: a state is the string by which one of two partial parses leads the other; every such dangling string is a suffix of a codeword, so the state set is finite (enumerated upfront). Start states come from codeword pairs where one is a proper prefix of the other; transitions append a codeword to the behind parse (shrinking the dangling, or flipping the lead). Edge weights are the extra message length (0 or positive), so Dijkstra yields the shortest ambiguous message, and parent pointers replay the two parses to print it. Verified against length-ordered brute-force enumeration on 40 random small codes; both samples reproduce. (The first version's search was correct but its replay had the "which parse is behind" test inverted, printing a 13-bit ambiguous message instead of the 9-bit optimum — caught by the sample check.)

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
