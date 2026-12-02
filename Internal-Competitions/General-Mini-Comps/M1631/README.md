# M1631 A Strange Elevator

Source: [HKOI Online Judge — M1631](https://judge.hkoi.org/task/M1631) · Standard I/O.

## Problem

A building has floors G/F (floor 0) to S/F. An elevator starts at G/F and has buttons +a_1, …, +a_N (1 ≤ a_i ≤ 20000, not necessarily distinct; N ≤ 5000): pressing +a_i moves the elevator up a_i floors, except that a move which would take it beyond S/F is skipped (the elevator stays put). A floor is *reachable* if some sequence of button presses lands the elevator exactly on it. Output the sum of the numbers of the unreachable floors among 1..S. S can be as large as 10^9.

Note: the judge page served a completely different, internally inconsistent statement in an earlier session (a "buy buttons at $1 each, find the minimum cost" task whose samples matched nothing). The version above — confirmed in a second session — is consistent with both samples, and is what is archived here.

## Answer

[solution.cpp](solution.cpp). A floor is reachable iff it is a non-negative integer combination of the a_i. Let m = min a_i and let dist[r] be the smallest reachable floor congruent to r (mod m), computed by Dijkstra's algorithm on the residue graph mod m (buttons grouped by residue, keeping only the smallest button per residue, which dominates the rest). A floor x is reachable iff dist[x mod m] ≤ x, so for each residue the reachable floors up to S form an arithmetic progression, summed in O(1) per residue; the answer is S(S+1)/2 minus the reachable sum (64-bit, with __int128 intermediates).

Validated against BFS reachability on 300 small random instances (0 mismatches). Samples: `10 2 / 2 4` → 25 (odd floors unreachable); `6 0` → 21 (nothing reachable).

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
