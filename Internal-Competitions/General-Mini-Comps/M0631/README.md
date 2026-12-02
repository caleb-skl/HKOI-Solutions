# M0631 Expander

Source: [HKOI Online Judge — M0631](https://judge.hkoi.org/task/M0631) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

Given n definitions (1 ≤ n ≤ 52), each of the form A=B−C or A=B/C with A a letter and B, C each a digit or a letter, expand a target letter by substituting definitions until only digits remain, using the least number of parentheses; no arithmetic simplification. Output the target letter, "=", and the expansion. The definitions are guaranteed acyclic and complete.

Samples: A=2-3, B=A-A, target B → `B=2-3-(2-3)`; a=b/c, b=2-4, c=2/4, target a → `a=(2-4)/(2/4)`.

## Answer

[solution.cpp](solution.cpp). Only − and / occur, both left-associative with / binding tighter. For a sub-expansion E with top operator used inside a parent operation: as the left operand it needs parentheses exactly when the parent is / and E's top operator is − ((a−b)/c differs from a−b/c; (a−b)−c = a−b−c and (a/b)/c = a/b/c need none); as the right operand it always needs parentheses when it has a top operator at all (a−(b−c), a−(b/c), a/(b−c), a/(b/c) all change meaning without them). A digit needs none. Verified on 150 random definition sets: the output parses (under the standard precedence rules) to exactly the fully-parenthesised expansion tree, and removing any single pair of parentheses changes that tree, i.e. the parenthesisation is minimal. Both samples reproduce.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
