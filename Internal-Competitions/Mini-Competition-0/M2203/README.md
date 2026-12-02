# M2203 Assemble

Source: [HKOI Online Judge — M2203](https://judge.hkoi.org/task/M2203) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

Given N strings of length S (N·S ≤ 10⁵), output a non-empty group maximising (group size) × (length of the group's longest common prefix). Any optimal group is accepted.

Samples: ABC/AAA/ABD → the pair ABC, ABD (score 4); ABE/ACH/ABK/ACP → all four (score 4).

## Answer

[solution.cpp](solution.cpp). Build a trie: the strings sharing any given prefix are exactly the subtree of that prefix's node, so the best group is the trie node maximising (pass count) × (depth); depth-S nodes cover singleton groups. Output every input string with the winning prefix. Verified against subset brute force on random small sets.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
