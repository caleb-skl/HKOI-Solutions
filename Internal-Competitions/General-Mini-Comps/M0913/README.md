# M0913 ls

Source: [HKOI Online Judge — M0913](https://judge.hkoi.org/task/M0913) · Standard I/O · Time limit 1.000 s · Memory limit 32 MB.

## Problem

Maintain a directory of files whose names are integers, under N operations: `1 x` creates file x; `2 x` deletes file x; `3` lists all current files by access time; `4` lists them by file name. For each listing, print the file names separated by single spaces on one line. (1 ≤ N ≤ 500,000.)

Sample: create 11, 12, 1, 2, 5, 3; list by access time; delete 11; list by access time; list by name →

```
11 12 1 2 5 3
12 1 2 5 3
1 2 3 5 12
```

## Answer

[solution.cpp](solution.cpp). "Access time" is never defined beyond the examples; the sample shows it is the creation order, oldest first (and the name listing is numeric, not lexicographic — see the last sample line). Each file therefore carries the counter of its creation operation, and two ordered sets — by (creation counter, name) and by name — support all operations in O(log F). The statement does not address creating an existing file or deleting a missing one; this solution refreshes an existing file's access time on re-creation and ignores a missing deletion, and an empty directory lists as an empty line. Verified against a reference implementation on 100 random operation sequences, including duplicate creates, missing deletes and empty listings (0 mismatches); the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
