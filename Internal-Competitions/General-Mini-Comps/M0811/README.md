# M0811 Alice's Bookshelf

Source: [HKOI Online Judge — M0811](https://judge.hkoi.org/task/M0811) · Standard I/O · Time limit 0.500 s · Memory limit 256 MB.

## Problem

Maintain a bookshelf under N commands: `1 X` puts a book numbered X on the shelf; `2` prints the smallest number on the shelf; `3` prints the largest; `4` removes the smallest book; `5` removes the largest book. Print one line per type-2 or type-3 command. (1 ≤ X ≤ 100,000; 1 ≤ N ≤ 100,000.)

Samples: commands 1 1, 1 3, 2, 3, 1 2, 2, 3, 1 4, 3 → `1 3 1 3 4`; commands 1 1, 1 3, 2, 4, 2 → `1 3` (the 4 removes the 1).

## Answer

[solution.cpp](solution.cpp). A Fenwick tree over the frequency array supports insertion, deletion and smallest/largest-present queries by order statistics, all in O(log 100,000). The statement does not address duplicates or commands on an empty shelf; this solution treats the shelf as a multiset (adding the same number twice puts two books, a removal takes one copy) and ignores commands on an empty shelf. Verified against a naive multiset simulation on 100 random command sequences (0 mismatches); both samples reproduce.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
