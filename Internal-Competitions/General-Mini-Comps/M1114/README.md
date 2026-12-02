# M1114 Sorting Stack

Source: [HKOI Online Judge — M1114](https://judge.hkoi.org/task/M1114) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

N books labelled 1..N stand in a stack, given from top to bottom. One operation pulls any one book out and puts it on top (the others keep their relative order). Output the minimum number of operations that sorts the stack into ascending order from top to bottom (1, 2, …, N). (1 ≤ N ≤ 100,000.)

Sample: stack 1, 3, 4, 2 → `2` (pull 2 to the top, then 1).

## Answer

[solution.cpp](solution.cpp). Books that are never pulled keep their relative order and finish below every pulled book, so in the sorted stack the unpulled books are exactly a suffix j+1, …, N, and they must appear in that order as a subsequence of the initial stack; the pulled books 1..j can always be pulled in the order j, j−1, …, 1 to land correctly on top. So the answer is N minus the length of the longest chain of consecutive values ending at N whose positions in the initial stack are increasing. Validated against BFS over all permutations with n ≤ 7 (0 mismatches); the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
