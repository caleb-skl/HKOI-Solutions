# M26CB Brainrot

Source: [HKOI Online Judge — M26CB](https://judge.hkoi.org/task/M26CB) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

Given a positive integer N (the statement's bound is 6767^6767, i.e. up to ~25,921 digits — read it as a string), rearrange its digits to form the smallest possible number that has no leading zero and does not contain "67" as a substring. A valid rearrangement always exists.

Samples: 6767 → 7766; 120734269 → 102234697.

## Answer

[solution.cpp](solution.cpp). Greedy left to right: place the smallest available digit that is legal (nonzero first; never '7' immediately after a '6') and keeps the remainder arrangeable. The remainder after placing d is always arrangeable when d ≠ '6' (descending order contains no "67" and the junction is safe); after a '6' it is arrangeable iff the remainder has no '7', or has some digit outside {6, 7} to step onto next — a remainder consisting only of 6s and 7s with a 7 present forces a "67". Verified against permutation brute force on random digit strings.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
