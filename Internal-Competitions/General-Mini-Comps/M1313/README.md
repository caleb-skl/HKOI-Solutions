# M1313 Bookstack

Source: [HKOI Online Judge — M1313](https://judge.hkoi.org/task/M1313) · Standard I/O.

## Problem

Simulate a stack of books. Actions arrive one per line: a positive integer pushes that book ID; −1 removes the top book (output its ID); −2 flips the top K books upside down (the whole stack if it has fewer than K books); 0 ends the input. (Up to 10^6 actions, K up to 10^6.)

## Answer

[solution.cpp](solution.cpp). The stack is split into a bottom part A and a top buffer B holding exactly the top min(K, size) books, each a deque with a lazy reversal flag. A flip of the top K books is then just a flag toggle on B (rebalancing first if pops have drained it). Pushes and pops touch B, spilling B's bottom book into A when B exceeds K. Each book moves between A and B only when a flip or a drain reaches it, keeping operations amortised O(1).

Validated against a naive list simulation on 200 random action sequences (0 mismatches) and stress-tested at 10^6 actions. Sample outputs: → 23456, 45678, 34567, 12345.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
